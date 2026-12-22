#include <JuceHeader.h>
#include "../PluginProcessor.h"
#include "NativeAudioRoute.h"
#include <memory>

namespace {
const auto background=juce::Colour(0xff202426);
const auto accent=juce::Colour(0xffd6b779);
const auto muted=juce::Colour(0xffa4aeac);

bool configureNativeLayout(SRVToneStudioAudioProcessor& processor){
    auto layout=processor.getBusesLayout();
    layout.inputBuses.set(0,juce::AudioChannelSet::mono());
    layout.outputBuses.set(0,juce::AudioChannelSet::stereo());
    for(int i=1;i<layout.outputBuses.size();++i)layout.outputBuses.set(i,juce::AudioChannelSet::disabled());
    return processor.setBusesLayout(layout)&&processor.getTotalNumInputChannels()==1&&processor.getTotalNumOutputChannels()==2;
}

class NativeHost final : private juce::AudioIODeviceCallback,private juce::MidiInputCallback {
public:
    NativeHost() : processor(std::make_unique<SRVToneStudioAudioProcessor>()),
        folder(juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
            .getChildFile("SRV Tone Studio").getChildFile("Standalone")),
        sessionFile(folder.getChildFile("last-session.srvtone")),
        audioFile(folder.getChildFile("audio-device.xml")){
        folder.createDirectory();
        // The native app is one physical guitar input and one stereo monitor
        // bus. DAW-only stem buses are deliberately disabled, not deleted.
        layoutOK=configureNativeLayout(*processor);
        restoreSession();
        if(!layoutOK)notice="Native stereo layout could not be established.";
        // Opening a device does NOT enable monitoring; every start is muted.
        auto xml=juce::XmlDocument::parse(audioFile);
        const auto error=devices.initialise(1,2,xml.get(),true);
        if(error.isNotEmpty())notice=error;
        devices.addAudioCallback(this);
        devices.addMidiInputDeviceCallback(juce::String{},this);
        registered=true;
    }
    ~NativeHost(){shutdown();}
    std::unique_ptr<SRVToneStudioAudioProcessor> processor;
    juce::AudioDeviceManager devices;
    srvNative::MonitorRoute route;
    const juce::File folder,sessionFile,audioFile;
    juce::String notice;
    bool firstRun()const{return !audioFile.existsAsFile();}
    void restart(){
        route.mute();
        // Prefer the current (possibly not yet saved) explicit setup.
        auto state=devices.createStateXml();
        if(!state)state=juce::XmlDocument::parse(audioFile);
        devices.closeAudioDevice();
        const auto error=devices.initialise(1,2,state.get(),true);
        if(error.isNotEmpty())notice=error;
        else notice="Audio device reopened. Monitoring remains muted.";
    }
    bool saveDevice(){
        if(auto xml=devices.createStateXml())return audioFile.replaceWithText(xml->toString());
        return true; // no explicit device configuration to save yet
    }
    bool saveSession(){
        if(!allowSessionWrite)return false;
        juce::MemoryBlock data;processor->getStateInformation(data);
        return data.getSize()>0&&sessionFile.replaceWithData(data.getData(),data.getSize());
    }
    void shutdown(){
        if(!registered)return;
        route.mute();
        devices.removeMidiInputDeviceCallback(juce::String{},this);
        devices.removeAudioCallback(this);registered=false;
        // Device configuration must be read before closing the current device.
        const bool deviceSaved=saveDevice();
        const bool sessionSaved=saveSession();
        if(!deviceSaved||!sessionSaved)
            juce::Logger::writeToLog("Vintage Blues Tone Studio: unable to save one or more standalone settings.");
        devices.closeAudioDevice();
        route.stop();
    }
private:
    bool layoutOK=false,registered=false,allowSessionWrite=true;
    juce::MidiBuffer midi;
    void handleIncomingMidiMessage(juce::MidiInput*,const juce::MidiMessage& message) override{
        if(message.isController())processor->pushNativeMidiCC(message.getChannel(),message.getControllerNumber(),message.getControllerValue());
    }
    void restoreSession(){
        if(!sessionFile.existsAsFile())return;
        juce::MemoryBlock data;
        if(sessionFile.getSize()>0&&sessionFile.getSize()<=2*1024*1024&&sessionFile.loadFileAsData(data)
           &&processor->restoreState(data.getData(),int(data.getSize()))){
            notice="Last session restored.";return;
        }
        // Do not silently destroy a corrupt or incompatible session.
        const auto backup=folder.getNonexistentChildFile("last-session-invalid",".srvtone",false);
        allowSessionWrite=sessionFile.copyFileTo(backup);
        notice=allowSessionWrite?"Previous session could not be restored; its original file was backed up.":
                                  "Previous session could not be restored; auto-save disabled to protect it.";
    }
    void audioDeviceAboutToStart(juce::AudioIODevice* device) override {
        route.stop();
        if(!device||!layoutOK){route.start(48000,false);return;}
        const double rate=device->getCurrentSampleRate();
        const int block=device->getCurrentBufferSizeSamples();
        const int inputs=device->getActiveInputChannels().countNumberOfSetBits();
        const int outputs=device->getActiveOutputChannels().countNumberOfSetBits();
        const bool usable=std::isfinite(rate)&&rate>=8000&&rate<=384000&&block>0&&inputs==1&&outputs>=1&&outputs<=2;
        if(!usable){route.start(rate,false);return;}
        try{
            processor->setRateAndBufferSizeDetails(rate,std::min(block,srvNative::maxBlock));
            processor->prepareToPlay(rate,std::min(block,srvNative::maxBlock));
            route.start(rate,true);
        }catch(...){route.start(rate,false);}
    }
    void audioDeviceStopped() override {
        route.stop();processor->releaseResources();
    }
    void audioDeviceError(const juce::String&) override {route.fail();}
    void audioDeviceIOCallbackWithContext(const float* const* input,int ni,float* const* output,int no,int n,
                                           const juce::AudioIODeviceCallbackContext&) override {
        try{
            route.render(input,ni,output,no,n,[this](float* l,float* r,int samples){
                float* stereo[]{l,r};
                // Non-owning two-channel view of the adapter's preallocated
                // memory; JUCE's small channel table is inline.
                juce::AudioBuffer<float> block(stereo,2,samples);
                midi.clear();processor->processBlock(block,midi);
            });
        }catch(...){route.fail();srvNative::clearOutputs(output,no,n);}
    }
};

juce::String channelNames(const juce::StringArray& names,const juce::BigInteger& active){
    juce::StringArray chosen;
    for(int i=0;i<names.size();++i)if(active[i])chosen.add(names[i]);
    return chosen.isEmpty()?"None":chosen.joinIntoString(" / ");
}

class NativeShell final : public juce::Component,private juce::Timer {
public:
    explicit NativeShell(NativeHost& h):host(h),editor(host.processor->createEditor()),
        selector(host.devices,1,1,1,2,true,false,false,false){
        setOpaque(true);
        editor->setResizable(false,false);
        editor->setSize(1280,960);
        addAndMakeVisible(*editor);
        addChildComponent(selector);
        selector.setItemHeight(26);
        for(auto* b:{&settings,&monitor,&restart,&save})addAndMakeVisible(*b);
        settings.onClick=[this]{showSettings(!showingSettings);};
        monitor.onClick=[this]{
            if(host.route.armed())host.route.mute();
            else if(!showingSettings)host.route.arm();
            update();
        };
        restart.onClick=[this]{host.restart();update();};
        save.onClick=[this]{
            const bool sessionSaved=host.saveSession(),deviceSaved=host.saveDevice();
            const bool ok=sessionSaved&&deviceSaved;
            host.notice=ok?"Standalone session saved.":"Could not save session or device settings.";
            update();
        };
        monitor.setTooltip("Enable the processed guitar monitor, or silence it immediately.");
        settings.setTooltip("Choose the guitar input, stereo output, sample rate and buffer.");
        volume.setSliderStyle(juce::Slider::LinearHorizontal);
        volume.setTextBoxStyle(juce::Slider::TextBoxRight,false,52,24);
        volume.setRange(-60,0,1);volume.setValue(srvNative::initialMonitorDb,juce::dontSendNotification);
        volume.setTextValueSuffix(" dB");volume.setDoubleClickReturnValue(true,srvNative::initialMonitorDb);
        volume.setColour(juce::Slider::trackColourId,accent);
        volume.setTooltip("Monitor-only output trim. Does not change the saved tone or Master fader.");
        volume.onValueChange=[this]{host.route.setMonitorDb(float(volume.getValue()));};
        addAndMakeVisible(volume);
        for(auto* l:{&deviceStatus,&channelStatus,&volumeLabel,&settingsHint}){
            l->setColour(juce::Label::textColourId,muted);
            l->setFont(juce::Font(juce::FontOptions(12.f)));
            l->setJustificationType(juce::Justification::centredLeft);addAndMakeVisible(*l);
        }
        volumeLabel.setText("Monitor",juce::dontSendNotification);
        settingsHint.setText("Select one guitar input and one or two hardware outputs. Lower the interface/headphone volume before enabling monitoring.",juce::dontSendNotification);
        showSettings(host.firstRun()||!host.route.ready());
        startTimerHz(8);
    }
    ~NativeShell()override{stopTimer();host.route.mute();}
    void paint(juce::Graphics& g) override {
        g.fillAll(background);
        g.setColour(juce::Colour(0xff353d3d));g.fillRect(0,0,getWidth(),70);
        g.setColour(accent);g.fillRect(0,69,getWidth(),1);
    }
    void resized() override {
        auto r=getLocalBounds();
        auto top=r.removeFromTop(36).reduced(5,4);
        settings.setBounds(top.removeFromLeft(136).reduced(2,0));
        monitor.setBounds(top.removeFromLeft(143).reduced(2,0));
        save.setBounds(top.removeFromRight(100).reduced(2,0));
        volume.setBounds(top.removeFromRight(153).reduced(2,0));
        volumeLabel.setBounds(top.removeFromRight(53).reduced(2,0));
        deviceStatus.setBounds(top.reduced(4,0));
        auto second=r.removeFromTop(34).reduced(5,3);
        restart.setBounds(second.removeFromRight(110).reduced(2,0));channelStatus.setBounds(second.reduced(4,0));
        auto view=r.reduced(4,0);
        if(view.getWidth()<=0||view.getHeight()<=0)return;
        // Keep original logical editor coordinates (and every drag surface)
        // unchanged. Scale its containing surface to the available display.
        const auto fit=srvNative::fitEditor(view.getWidth(),view.getHeight());
        editor->setBounds(0,0,1280,960);
        editor->setTransform(juce::AffineTransform::scale(fit.scale).translated(float(view.getX()+fit.x),float(view.getY()+fit.y)));
        auto panel=view.withSizeKeepingCentre(std::min(720,view.getWidth()),view.getHeight()).reduced(12);
        settingsHint.setBounds(panel.removeFromTop(48));selector.setBounds(panel);
    }
private:
    NativeHost& host;
    std::unique_ptr<juce::AudioProcessorEditor> editor;
    juce::AudioDeviceSelectorComponent selector;
    juce::TextButton settings{"Audio Settings"},monitor{"Enable monitor"},restart{"Restart audio"},save{"Save session"};
    juce::Slider volume;
    juce::Label deviceStatus,channelStatus,volumeLabel,settingsHint;
    bool showingSettings=false;
    void showSettings(bool show){
        if(show)host.route.mute();
        else if(showingSettings&&!host.saveDevice())host.notice="Could not save the audio device settings.";
        showingSettings=show;
        editor->setVisible(!show);selector.setVisible(show);settingsHint.setVisible(show);
        settings.setButtonText(show?"Back to studio":"Audio Settings");
        resized();update();
    }
    void timerCallback() override{update();}
    void update(){
        const bool active=host.route.armed(),ready=host.route.ready();
        monitor.setEnabled(ready&&!showingSettings);
        monitor.setButtonText(active?"Mute monitor":"Enable monitor");
        monitor.setColour(juce::TextButton::buttonColourId,active?juce::Colour(0xff447955):juce::Colour(0xff884c42));
        auto* device=host.devices.getCurrentAudioDevice();
        juce::String info,channels;
        if(device){
            const auto rate=device->getCurrentSampleRate();
            const int buffer=device->getCurrentBufferSizeSamples();
            const int reported=std::max(0,device->getInputLatencyInSamples())+std::max(0,device->getOutputLatencyInSamples())+host.processor->getLatencySamples();
            info=host.devices.getCurrentAudioDeviceType()+" | "+juce::String(rate/1000.,1)+" kHz | "+juce::String(buffer)+" samples";
            if(rate>0)info+=" | "+juce::String(1000.*reported/rate,1)+" ms reported";
            juce::AudioDeviceManager::AudioDeviceSetup setup;host.devices.getAudioDeviceSetup(setup);
            channels="IN: "+setup.inputDeviceName+" / "+channelNames(device->getInputChannelNames(),device->getActiveInputChannels())+
                "   OUT: "+setup.outputDeviceName+" / "+channelNames(device->getOutputChannelNames(),device->getActiveOutputChannels());
        }else {info="No audio device";channels="Select an audio input and output in Audio Settings.";}
        if(!ready)channels+=" | Audio not ready - verify channel selection / restart.";
        else if(!active)channels+=" | MUTED";
        else channels+=" | MONITOR ON";
        if(host.notice.isNotEmpty())channels+=" | "+host.notice;
        deviceStatus.setText(info,juce::dontSendNotification);deviceStatus.setTooltip(info);
        channelStatus.setText(channels,juce::dontSendNotification);channelStatus.setTooltip(channels);
    }
};

class StudioWindow final : public juce::DocumentWindow {
public:
    explicit StudioWindow(NativeHost& host):DocumentWindow("Vintage Blues Tone Studio - Standalone v0.21.10",background,juce::DocumentWindow::allButtons){
        setUsingNativeTitleBar(true);
        setResizable(true,false);
        setResizeLimits(820,620,1920,1440);
        setContentOwned(new NativeShell(host),false);
        if(auto* display=juce::Desktop::getInstance().getDisplays().getPrimaryDisplay()){
            const auto screen=display->userArea;
            centreWithSize(std::max(320,std::min(1280,screen.getWidth()-24)),std::max(240,std::min(1060,screen.getHeight()-24)));
        }else centreWithSize(1280,1060);
        setVisible(true);
    }
    void closeButtonPressed() override{juce::JUCEApplication::getInstance()->systemRequestedQuit();}
};

int selfTest(){
    try{
        auto direct=std::make_unique<SRVToneStudioAudioProcessor>(),native=std::make_unique<SRVToneStudioAudioProcessor>();
        if(!configureNativeLayout(*direct)||!configureNativeLayout(*native))return 2;
        direct->setCurrentProgram(49);
        direct->set(srv::laneId(0,srv::drive),4.25f);
        // New capture trims persist independently, even when a capture is not loaded.
        for(int l=0;l<srv::laneCount;++l)for(size_t i=0;i<srv::NamToneCount;++i)
            direct->set(srv::namToneId(l,i),float(l)-float(i));
        juce::MemoryBlock state;direct->getStateInformation(state);
        if(!native->restoreState(state.getData(),int(state.getSize()))||native->getCurrentProgram()!=49
           ||native->value(srv::laneId(0,srv::drive))!=direct->value(srv::laneId(0,srv::drive)))return 3;
        for(int l=0;l<srv::laneCount;++l)for(size_t i=0;i<srv::NamToneCount;++i)
            if(native->value(srv::namToneId(l,i))!=direct->value(srv::namToneId(l,i)))return 10;
        constexpr int n=4096;constexpr double rate=48000.;
        for(auto* p:{direct.get(),native.get()}){p->setRateAndBufferSizeDetails(rate,n);p->prepareToPlay(rate,n);}
        std::array<float,n> guitar{},l{},r{};
        juce::AudioBuffer<float> ref(2,n);
        for(int i=0;i<n;++i){guitar[size_t(i)]=.07f*std::sin(2.f*srv::pi*110.f*float(i)/float(rate));ref.setSample(0,i,guitar[size_t(i)]);}
        ref.clear(1,0,n);
        juce::MidiBuffer midi;direct->processBlock(ref,midi);
        srvNative::MonitorRoute route;route.start(rate,true);route.setMonitorDb(0);
        if(!route.arm())return 4;
        const float* in[]{guitar.data()};float* out[]{l.data(),r.data()};
        if(!route.render(in,1,out,2,n,[&](float* a,float* b,int samples){
            float* ptr[]{a,b};juce::AudioBuffer<float> block(ptr,2,samples);native->processBlock(block,midi);
        }))return 5;
        float peak=0;
        for(int i=1500;i<n;++i){
            if(!std::isfinite(l[size_t(i)])||!std::isfinite(r[size_t(i)]))return 6;
            if(std::abs(l[size_t(i)]-std::clamp(ref.getSample(0,i),-1.f,1.f))>1.e-6f||
               std::abs(r[size_t(i)]-std::clamp(ref.getSample(1,i),-1.f,1.f))>1.e-6f)return 7;
            peak=std::max(peak,std::abs(l[size_t(i)]));
        }
        return peak>1.e-5f?0:8;
    }catch(...){return 9;}
}

class StudioApplication final : public juce::JUCEApplication {
public:
    const juce::String getApplicationName() override{return "Vintage Blues Tone Studio Standalone";}
    const juce::String getApplicationVersion() override{return "0.21.10";}
    bool moreThanOneInstanceAllowed() override{return getCommandLineParameterArray().contains("--self-test");}
    void initialise(const juce::String&) override {
        if(getCommandLineParameterArray().contains("--self-test")){setApplicationReturnValue(selfTest());quit();return;}
        host=std::make_unique<NativeHost>();window=std::make_unique<StudioWindow>(*host);
    }
    void shutdown() override {
        if(host)host->route.mute();
        window.reset();
        if(host)host->shutdown();
        host.reset();
    }
    void systemRequestedQuit() override{quit();}
    void anotherInstanceStarted(const juce::String&) override{if(window){window->setVisible(true);window->toFront(true);}}
private:
    std::unique_ptr<NativeHost> host;
    std::unique_ptr<StudioWindow> window;
};
}

START_JUCE_APPLICATION(StudioApplication)
