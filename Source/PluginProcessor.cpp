#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <chrono>
namespace {
juce::String js(const std::string& s){return juce::String(s);}
}
SRVToneStudioAudioProcessor::SRVToneStudioAudioProcessor()
    : AudioProcessor(BusesProperties().withInput("Guitar",juce::AudioChannelSet::mono(),true)
                                      .withOutput("Main mix",juce::AudioChannelSet::stereo(),true)
                                      .withOutput("Signal Chain A",juce::AudioChannelSet::stereo(),true)
                                      .withOutput("Signal Chain B",juce::AudioChannelSet::stereo(),true)
                                      .withOutput("Signal Chain C",juce::AudioChannelSet::stereo(),true)
                                      .withOutput("Signal Chain D",juce::AudioChannelSet::stereo(),true)),
      parameters(*this,nullptr,"SRV_PARAMETERS",layout()){
    for(size_t i=0;i<srv::midiSpecs.size();++i)rawMidi[i]=parameters.getRawParameterValue(srv::midiSpecs[i].id);
    for(auto& c:nativeCC)c.store(-1);
    for(auto& p:midiWahPositions)p.store(0);
    for(size_t i=0;i<srv::PerfCount;++i)rawPerf[i]=parameters.getRawParameterValue(srv::perfSpecs[i].id);
    for(size_t i=0;i<srv::MainCount;++i)rawMain[i]=parameters.getRawParameterValue(srv::mainSpecs[i].id);
    for(size_t i=0;i<srv::frontCount;++i)rawFront[i]=parameters.getRawParameterValue(js(srv::frontId(i)));
    for(size_t i=0;i<srv::extraMask;++i)rawGlobalBoard[i]=parameters.getRawParameterValue(js(srv::boardId(-1,i)));
    for(int l=0;l<srv::laneCount;++l){
        for(size_t i=0;i<srv::CabCount;++i)rawCab[l][i]=parameters.getRawParameterValue(js(srv::cabId(l,i)));
        for(size_t i=0;i<srv::FXCount;++i)rawFx[l][i]=parameters.getRawParameterValue(js(srv::fxId(l,i)));
        for(size_t i=0;i<srv::NamToneCount;++i)rawNamTone[l][i]=parameters.getRawParameterValue(js(srv::namToneId(l,i)));
        for(size_t i=0;i<srv::BoardCount;++i)rawBoard[l][i]=parameters.getRawParameterValue(js(srv::boardId(l,i)));
        for(size_t i=0;i<srv::CircuitCount;++i)rawCircuit[l][i]=parameters.getRawParameterValue(js(srv::circuitId(l,i)));
        for(size_t i=0;i<srv::Count;++i)rawTone[size_t(l)][i]=parameters.getRawParameterValue(js(srv::laneId(l,i)));
        for(size_t i=0;i<srv::MixCount;++i)rawMix[size_t(l)][i]=parameters.getRawParameterValue(js(srv::mixId(l,i)));
    }
    for(size_t i=0;i<srv::InputCount;++i)rawPickup[i]=parameters.getRawParameterValue(js(srv::inputId(i)));
    for(int a=0;a<2;++a)for(size_t i=0;i<srv::AuxCount;++i)rawAux[a][i]=parameters.getRawParameterValue(js(srv::auxId(a,i)));
    for(int l=0;l<srv::laneCount;++l){for(int a=0;a<2;++a)rawSends[l][a]=parameters.getRawParameterValue(js(srv::sendId(l,a)));
        rawAmpDetail[l]=parameters.getRawParameterValue(js(srv::ampDetailId(l)));
        rawLegacyPower[l]=parameters.getRawParameterValue(js(srv::legacyPowerId(l)));}
    for(int l=-1;l<srv::laneCount;++l)rawTSDetail[l+1]=parameters.getRawParameterValue(js(srv::tsDetailId(l)));
    for(int l=0;l<srv::laneCount;++l){laneInputs[l].store(0);lanePreFader[l].store(0);matchTrims[l].store(0);lanePeaks[l].store(0);rotorRates[l].store(0);rotorAngles[l].store(0);hornRates[l].store(0);hornAngles[l].store(0);}
    setLatencySamples(srv::RigEngine::latencySamples);
    setCurrentProgram(49);
}
juce::StringArray SRVToneStudioAudioProcessor::choices(const char* list){
    return juce::StringArray::fromTokens(juce::String(list),"|","");
}
juce::AudioProcessorValueTreeState::ParameterLayout SRVToneStudioAudioProcessor::layout(){
    juce::AudioProcessorValueTreeState::ParameterLayout result;
    auto d=srv::rigDefaults();
    auto add=[&](const srv::Spec& s,const std::string& id,const juce::String& title,float def){
        const juce::ParameterID pid{js(id),1};
        if(s.choices)result.add(std::make_unique<juce::AudioParameterChoice>(pid,title,choices(s.choices),int(def)));
        else result.add(std::make_unique<juce::AudioParameterFloat>(pid,title,juce::NormalisableRange<float>(s.min,s.max,s.step),def,juce::AudioParameterFloatAttributes().withLabel(s.unit)));
    };
    for(size_t i=0;i<srv::mainLeft;++i)add(srv::mainSpecs[i],srv::mainSpecs[i].id,srv::mainSpecs[i].name,d.main[i]);
    for(size_t i=0;i<srv::frontCount;++i)add(srv::specs[i],srv::frontId(i),juce::String("Global ")+srv::specs[i].name,d.front[i]);
    for(int l=0;l<srv::laneCount;++l){
        auto prefix=juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l))+" ";
        for(size_t i=0;i<srv::Count;++i)add(srv::specs[i],srv::laneId(l,i),l==0?juce::String(srv::specs[i].name):prefix+srv::specs[i].name,d.lanes[l].tone[i]);
        for(size_t i=0;i<srv::MixCount;++i)add(srv::mixSpecs[i],srv::mixId(l,i),prefix+srv::mixSpecs[i].name,d.lanes[l].mix[i]);
    }
    // Append new IDs after all existing IDs. Physical stomp switches are
    // actual binary parameters, so ButtonAttachment and automation agree.
    auto addBoard=[&](int lane,const srv::BoardValues& b,const juce::String& prefix,size_t first=0,size_t end=srv::ts10On){
        for(size_t i=first;i<end;++i){
            bool isSwitch=false;for(int d=0;d<srv::laneDeviceCount;++d)if(srv::deviceDescription(d).on==i)isSwitch=true;
            auto id=srv::boardId(lane,i);auto& s=srv::boardSpecs[i];
            if(isSwitch)result.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID{js(id),1},prefix+s.name,b[i]>.5f));
            else add(s,id,prefix+s.name,b[i]);
        }
    };
    addBoard(-1,d.frontBoard,"Global board ");
    for(int l=0;l<srv::laneCount;++l){
        auto prefix=juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l))+" ";
        addBoard(l,d.lanes[l].board,prefix+"board ");
        for(size_t i=0;i<srv::sss002Mode;++i)add(srv::circuitSpecs[i],srv::circuitId(l,i),prefix+srv::circuitSpecs[i].name,d.lanes[l].circuit[i]);
    }
    // Append new parameters after the entire v0.4.1 parameter layout.
    addBoard(-1,d.frontBoard,"Global board ",srv::ts10On,srv::boardLayout);
    for(int l=0;l<srv::laneCount;++l){
        auto prefix=juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l))+" ";
        addBoard(l,d.lanes[l].board,prefix+"board ",srv::ts10On,srv::boardLayout);
        for(size_t i=0;i<srv::fxMask;++i){
            auto& s=srv::fxSpecs[i];auto id=srv::fxId(l,i);
            if(i<=srv::rotaryOn||i==srv::namOn||i==srv::irOn)
                result.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID{js(id),1},prefix+s.name,s.def>.5f));
            else add(s,id,prefix+s.name,s.def);
        }
    }
    for(size_t i=0;i<srv::PerfCount;++i)add(srv::perfSpecs[i],srv::perfSpecs[i].id,srv::perfSpecs[i].name,d.performance[i]);
    for(size_t first: {size_t(0),size_t(srv::firstSide)})for(int l=0;l<srv::laneCount;++l)for(size_t i=first;i<(first==0?size_t(srv::firstSide):size_t(srv::eraCabA));++i)add(srv::cabSpecs[i],srv::cabId(l,i),juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l))+" "+srv::cabSpecs[i].name,d.lanes[l].cabExtra[i]);
    // v0.7: append only; never change the original amp choice range or IDs.
    for(int l=0;l<srv::laneCount;++l)for(size_t i=srv::sss002Mode;i<srv::bbMode;++i)add(srv::circuitSpecs[i],srv::circuitId(l,i),juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l))+" "+srv::circuitSpecs[i].name,d.lanes[l].circuit[i]);
    // v0.8: chain layout and post FX sequence appended after all old IDs.
    addBoard(-1,d.frontBoard,"Global board ",srv::boardLayout,srv::boardFullSequence);
    for(int l=0;l<srv::laneCount;++l){
        auto prefix=juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l))+" ";
        addBoard(l,d.lanes[l].board,prefix+"board ",srv::boardLayout,srv::boardFullSequence);
        for(size_t i=srv::fxMask;i<srv::fxLegacyOrder;++i)add(srv::fxSpecs[i],srv::fxId(l,i),prefix+srv::fxSpecs[i].name,d.lanes[l].fx[i]);
    }
    // v0.9: append only. All v0.8 parameter indices and choice ranges remain unchanged.
    for(size_t i=0;i<srv::InputCount;++i)add(srv::inputSpecs[i],srv::inputId(i),juce::String("Input ")+srv::inputSpecs[i].name,d.studio.pickup[i]);
    for(int a=0;a<2;++a){
        auto prefix=juce::String("Aux ")+juce::String::charToString(juce::juce_wchar('A'+a))+" ";
        for(size_t i=0;i<srv::AuxCount;++i)add(srv::auxSpecs[i],srv::auxId(a,i),prefix+srv::auxSpecs[i].name,d.studio.aux[a][i]);
    }
    for(int l=0;l<srv::laneCount;++l){
        auto prefix=juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l))+" ";
        for(int a=0;a<2;++a)add(srv::sendSpec,srv::sendId(l,a),prefix+"Send "+juce::String::charToString(juce::juce_wchar('A'+a)),0);
        add(srv::detailSpec,srv::ampDetailId(l),prefix+"Amp circuit refinement",0);
        add(srv::legacySwitchSpec,srv::legacyPowerId(l),"Global legacy rack "+juce::String(l+1)+" power",1);
    }
    for(int l=-1;l<srv::laneCount;++l)add(srv::detailSpec,srv::tsDetailId(l),l<0?juce::String("Global TS circuit refinement"):juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l))+" TS circuit refinement",0);
    // v0.10: append one full-chain order parameter for each of five boards.
    for(int l=-1;l<srv::laneCount;++l)add(srv::boardSpecs[srv::boardFullSequence],srv::boardId(l,srv::boardFullSequence),
        l<0?juce::String("Global full chain order"):juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l))+" full chain order",0);
    for(int l=0;l<srv::laneCount;++l)add(srv::fxSpecs[srv::fxLegacyOrder],srv::fxId(l,srv::fxLegacyOrder),
        juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l))+" legacy rack reorder",0);
    // v0.13.1: append stereo trims, legacy master and rack installation.
    for(size_t i=srv::mainLeft;i<srv::MainCount;++i)add(srv::mainSpecs[i],srv::mainSpecs[i].id,srv::mainSpecs[i].name,d.main[i]);
    // v0.16: append all Bluesbreaker parameters after the legacy layout.
    for(int l=0;l<srv::laneCount;++l)for(size_t i=srv::bbMode;i<srv::eraAmp;++i)add(srv::circuitSpecs[i],srv::circuitId(l,i),juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l))+" "+srv::circuitSpecs[i].name,d.lanes[l].circuit[i]);
    // v0.17: lane-only additional pedal parameters, appended to v0.16.
    for(int l=0;l<srv::laneCount;++l){
        auto prefix=juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l))+" ";
        addBoard(l,d.lanes[l].board,prefix+"board ",srv::extraMask,srv::baseBoardCount);
    }
    // v0.17.1: append second instances and per-lane idle gate after every old ID.
    for(int l=0;l<srv::laneCount;++l){
        auto prefix=juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l))+" ";
        addBoard(l,d.lanes[l].board,prefix+"board ",srv::baseBoardCount,srv::wahCircuit);
    }
    // v0.18: new models and variants are appended, never inserted in earlier IDs.
    for(int l=0;l<srv::laneCount;++l){
        auto prefix=juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l))+" ";
        for(size_t i=srv::eraAmp;i<srv::hendrixAmp;++i)add(srv::circuitSpecs[i],srv::circuitId(l,i),prefix+srv::circuitSpecs[i].name,d.lanes[l].circuit[i]);
        for(size_t i=srv::eraCabA;i<srv::hendrixCabA;++i)add(srv::cabSpecs[i],srv::cabId(l,i),prefix+srv::cabSpecs[i].name,d.lanes[l].cabExtra[i]);
        addBoard(l,d.lanes[l].board,prefix+"board ",srv::wahCircuit,srv::octCircuit);
    }
    // v0.20.2: append only, preserve every existing automation index.
    for(int l=0;l<srv::laneCount;++l){
        auto prefix=juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l))+" NAM ";
        for(size_t i=0;i<srv::NamToneCount;++i)add(srv::namToneSpecs[i],srv::namToneId(l,i),prefix+srv::namToneSpecs[i].name,d.lanes[l].namTone[i]);
    }
    // v0.21.1: append new selectors after all v0.21.0 IDs and choice ranges.
    for(int l=0;l<srv::laneCount;++l){
        auto prefix=juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l))+" ";
        for(size_t i=srv::hendrixAmp;i<srv::midCenturyAmp;++i)add(srv::circuitSpecs[i],srv::circuitId(l,i),prefix+srv::circuitSpecs[i].name,d.lanes[l].circuit[i]);
        for(size_t i=srv::hendrixCabA;i<srv::midCenturyCabA;++i)add(srv::cabSpecs[i],srv::cabId(l,i),prefix+srv::cabSpecs[i].name,d.lanes[l].cabExtra[i]);
        addBoard(l,d.lanes[l].board,prefix+"board ",srv::octCircuit,srv::vibeInstall);
    }
    // v0.21.2 append after all v0.21.1 automation indices.
    for(int l=0;l<srv::laneCount;++l){
        auto prefix=juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l))+" ";
        for(size_t i=srv::midCenturyAmp;i<srv::rotaryMicType;++i)add(srv::circuitSpecs[i],srv::circuitId(l,i),prefix+srv::circuitSpecs[i].name,d.lanes[l].circuit[i]);
        for(size_t i=srv::midCenturyCabA;i<srv::CabCount;++i)add(srv::cabSpecs[i],srv::cabId(l,i),prefix+srv::cabSpecs[i].name,d.lanes[l].cabExtra[i]);
    }
    // v0.21.4: append new rotary microphone IDs after every previous lane/cab ID.
    for(int l=0;l<srv::laneCount;++l){
        auto prefix=juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l))+" ";
        for(size_t i=srv::rotaryMicType;i<srv::chainLevelTrim;++i)add(srv::circuitSpecs[i],srv::circuitId(l,i),prefix+srv::circuitSpecs[i].name,d.lanes[l].circuit[i]);
    }
    // v0.21.5: add after ALL existing per-lane rotary IDs.
    for(int l=0;l<srv::laneCount;++l){
        auto prefix=juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l))+" ";
        for(size_t i=srv::chainLevelTrim;i<srv::CircuitCount;++i)add(srv::circuitSpecs[i],srv::circuitId(l,i),prefix+srv::circuitSpecs[i].name,d.lanes[l].circuit[i]);
    }
    for(const auto& spec:srv::midiSpecs)add(spec,spec.id,spec.name,spec.def);
    for(int l=0;l<srv::laneCount;++l){const auto prefix=juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l))+" ";addBoard(l,d.lanes[l].board,prefix+"board ",srv::vibeInstall,srv::BoardCount);}
    return result;
}
bool SRVToneStudioAudioProcessor::isBusesLayoutSupported(const BusesLayout& b)const{
    auto in=b.getMainInputChannelSet(),out=b.getMainOutputChannelSet();
    for(int i=1;i<b.outputBuses.size();++i)if(b.getChannelSet(false,i).size()!=0&&b.getChannelSet(false,i)!=juce::AudioChannelSet::stereo())return false;
    return (in==juce::AudioChannelSet::mono()&&(out==juce::AudioChannelSet::mono()||out==juce::AudioChannelSet::stereo()))
        ||(in==juce::AudioChannelSet::stereo()&&out==juce::AudioChannelSet::stereo());
}
void SRVToneStudioAudioProcessor::prepareToPlay(double sr,int block){
    cancelLevelMatch();hostBlock.store(block);engine.prepare(sr);setLatencySamples(srv::RigEngine::latencySamples);
    deadlineRate.store(sr);{std::lock_guard<std::mutex> lock(assetMutex);modelRate=sr;assetsPrepared=true;reloadAssetsLocked();}
    cpuPeak.store(0);preMixPeak.store(0);headroomMin.store(1);overBudget.store(0);
    inputPeak.store(0);outputPeak.store(0);for(auto& p:mainOutputPeaks)p.store(0);
}
void SRVToneStudioAudioProcessor::processBlock(juce::AudioBuffer<float>& b,juce::MidiBuffer& midi){
    juce::ScopedNoDenormals noDenormals;
    const int in=getMainBusNumInputChannels(),out=getMainBusNumOutputChannels(),n=b.getNumSamples();
    if(!engine.isPrepared()||in<1||out<1||out>2||b.getNumChannels()<out){midi.clear();b.clear();for(auto& p:mainOutputPeaks)p.store(0);return;}
    if(n<=0){midi.clear();return;}hostBlock.store(n,std::memory_order_relaxed);
    const auto started=std::chrono::steady_clock::now();
    float inMag=0;for(int ch=0;ch<in;++ch)inMag=std::max(inMag,b.getMagnitude(ch,0,n));
    if(in==1&&out==2)b.copyFrom(1,0,b,0,0,n);
    for(int c=getTotalNumOutputChannels();c<b.getNumChannels();++c)b.clear(c,0,n);
    srv::StemOutputs stems{};
    for(int l=0;l<srv::laneCount;++l)if(stemAvailable(l)){
        int a=getChannelIndexInProcessBlockBuffer(false,l+1,0),z=getChannelIndexInProcessBlockBuffer(false,l+1,1);
        if(a>=out&&z>=out&&a<b.getNumChannels()&&z<b.getNumChannels())stems[l]={b.getWritePointer(a),b.getWritePointer(z)};
    }
    srv::RigSettings p{};
    for(size_t i=0;i<srv::PerfCount;++i)p.performance[i]=rawPerf[i]->load(std::memory_order_relaxed);
    for(size_t i=0;i<srv::MainCount;++i)p.main[i]=rawMain[i]->load(std::memory_order_relaxed);
    for(size_t i=0;i<srv::frontCount;++i)p.front[i]=rawFront[i]->load(std::memory_order_relaxed);
    p.frontBoard=srv::boardDefaults();
    for(size_t i=0;i<srv::extraMask;++i)p.frontBoard[i]=rawGlobalBoard[i]->load(std::memory_order_relaxed);
    for(int l=0;l<srv::laneCount;++l){
        for(size_t i=0;i<srv::CabCount;++i)p.lanes[l].cabExtra[i]=rawCab[l][i]->load(std::memory_order_relaxed);
        for(size_t i=0;i<srv::FXCount;++i)p.lanes[l].fx[i]=rawFx[l][i]->load(std::memory_order_relaxed);
        for(size_t i=0;i<srv::NamToneCount;++i)p.lanes[l].namTone[i]=rawNamTone[l][i]->load(std::memory_order_relaxed);
        for(size_t i=0;i<srv::BoardCount;++i)p.lanes[l].board[i]=rawBoard[l][i]->load(std::memory_order_relaxed);
        for(size_t i=0;i<srv::CircuitCount;++i)p.lanes[l].circuit[i]=rawCircuit[l][i]->load(std::memory_order_relaxed);
        for(size_t i=0;i<srv::Count;++i)p.lanes[l].tone[i]=rawTone[l][i]->load(std::memory_order_relaxed);
        for(size_t i=0;i<srv::MixCount;++i)p.lanes[l].mix[i]=rawMix[l][i]->load(std::memory_order_relaxed);
    }
    for(size_t i=0;i<srv::InputCount;++i)p.studio.pickup[i]=rawPickup[i]->load(std::memory_order_relaxed);
    for(int a=0;a<2;++a)for(size_t i=0;i<srv::AuxCount;++i)p.studio.aux[a][i]=rawAux[a][i]->load(std::memory_order_relaxed);
    for(int l=0;l<srv::laneCount;++l){
        for(int a=0;a<2;++a)p.studio.sends[l][a]=rawSends[l][a]->load(std::memory_order_relaxed);
        p.studio.ampDetail[l]=rawAmpDetail[l]->load(std::memory_order_relaxed);
        p.studio.legacyGlobalPower[l]=rawLegacyPower[l]->load(std::memory_order_relaxed);
    }
    for(int l=-1;l<srv::laneCount;++l)p.studio.tsDetail[l+1]=rawTSDetail[l+1]->load(std::memory_order_relaxed);
    applyMidi(p,midi);midi.clear();
    modeledInputK.store(srv::effectiveInputLoadK(p),std::memory_order_relaxed);
    std::array<srv::ExternalLane,srv::laneCount> active{};
    for(int l=0;l<srv::laneCount;++l){if(p.lanes[l].fx[srv::namOn]>.5f)active[l].amp=namSlot[l].acquire();if(p.lanes[l].fx[srv::irOn]>.5f)active[l].cabinet=irSlot[l].acquire();if(p.lanes[l].cabExtra[srv::cabMode]>.5f&&p.lanes[l].cabExtra[srv::secondIR]>.5f)active[l].cabinetB=irBSlot[l].acquire();}
    engine.process(b.getArrayOfWritePointers(),out,n,p,&active,&stems);
    for(int l=0;l<srv::laneCount;++l){
        laneInputs[l].store(engine.laneInputPeaks()[l],std::memory_order_relaxed);
        lanePreFader[l].store(engine.lanePreFaderPeaks()[l],std::memory_order_relaxed);
    }
    int phase=matchStatus.load(std::memory_order_acquire);
    if(phase==1){
        matchCapture.begin(engine.activeMask());
        const unsigned m=matchCapture.mask;
        int expected=1;matchStatus.compare_exchange_strong(expected,m&&(m&(m-1))?2:4,std::memory_order_release);
        phase=matchStatus.load(std::memory_order_acquire);
    }
    if(phase==2){
        std::array<float,srv::laneCount> result{};
        const auto code=matchCapture.add(engine.activeMask(),engine.laneEnergy(),engine.laneSamples(),n,float(deadlineRate.load()),inMag,result);
        if(code!=0){
            if(code>0){for(int l=0;l<srv::laneCount;++l)matchTrims[l].store(result[l]);matchMask.store(matchCapture.mask);}
            int expected=2;matchStatus.compare_exchange_strong(expected,code>0?3:4,std::memory_order_release);
        }
    }
    for(int l=0;l<srv::laneCount;++l){namSlot[l].release();irSlot[l].release();irBSlot[l].release();}
    const float cpu=float(std::chrono::duration<double>(std::chrono::steady_clock::now()-started).count()*deadlineRate.load()/n);
    float outMag=0;std::array<float,2> lr{};for(int ch=0;ch<out;++ch){lr[ch]=b.getMagnitude(ch,0,n);outMag=std::max(outMag,lr[ch]);}
    auto hold=[](std::atomic<float>& a,float v){auto old=a.load(std::memory_order_relaxed);if(std::isfinite(v)&&v>old)a.compare_exchange_strong(old,v,std::memory_order_relaxed);};
    for(int ch=0;ch<out;++ch)hold(mainOutputPeaks[ch],lr[ch]);if(out==1)mainOutputPeaks[1].store(0,std::memory_order_relaxed);
    hold(inputPeak,inMag);hold(outputPeak,outMag);hold(cpuPeak,cpu);hold(preMixPeak,engine.preLimiterPeak());
    auto h=headroomMin.load();const float hg=engine.headroomGain();if(hg<h)headroomMin.compare_exchange_strong(h,hg);if(cpu>1)overBudget.fetch_add(1,std::memory_order_relaxed);
    for(int l=0;l<srv::laneCount;++l){hold(lanePeaks[l],engine.lanePeaks()[l]);rotorRates[l].store(engine.motorRates()[l],std::memory_order_relaxed);rotorAngles[l].store(engine.motorAngles()[l],std::memory_order_relaxed);hornRates[l].store(engine.hornMotorRates()[l],std::memory_order_relaxed);hornAngles[l].store(engine.hornMotorAngles()[l],std::memory_order_relaxed);}
}
// Native MIDI input callback only publishes the last relevant CC. No
// parameter notifications, host callbacks or locks from the MIDI thread.
void SRVToneStudioAudioProcessor::pushNativeMidiCC(int channel,int cc,int v) noexcept {
    if(channel<1||channel>16||cc<0||cc>127||v<0||v>127)return;
    int filter=int(rawMidi[0]->load(std::memory_order_relaxed));if(filter&&filter!=channel)return;
    for(size_t i=0;i<nativeCC.size();++i)if(int(rawMidi[i+1]->load(std::memory_order_relaxed))==cc)
        nativeCC[i].store((channel<<14)|(cc<<7)|v,std::memory_order_release);
}
void SRVToneStudioAudioProcessor::applyMidi(srv::RigSettings& p,juce::MidiBuffer& midi) noexcept {
    const auto epoch=midiEpoch.load(std::memory_order_acquire);
    if(epoch!=lastMidiEpoch){for(auto& m:midiWah)m={};lastMidiEpoch=epoch;}
    const int channel=int(rawMidi[0]->load(std::memory_order_relaxed));
    for(size_t i=0;i<midiWah.size();++i){
        const auto& b=i?p.lanes[i-1].board:p.frontBoard;
        const auto& t=i?p.lanes[i-1].tone:p.front;
        midiWah[i].configure(channel,int(rawMidi[i+1]->load(std::memory_order_relaxed)),
            srv::boardValue(b,srv::modularBoard)>.5f?b[srv::wahPos]:t[srv::wahPosition]);
        const int pending=nativeCC[i].exchange(-1,std::memory_order_acq_rel);
        if(pending>=0)midiWah[i].receive(pending>>14,(pending>>7)&127,pending&127);
    }
    for(const auto metadata:midi){
        if(metadata.numBytes!=3)continue;
        auto* data=metadata.data;
        if((data[0]&0xf0)!=0xb0)continue;
        for(auto& m:midiWah)m.receive((data[0]&15)+1,data[1],data[2]);
    }
    for(size_t i=0;i<midiWah.size();++i){
        auto& b=i?p.lanes[i-1].board:p.frontBoard;
        auto& t=i?p.lanes[i-1].tone:p.front;
        auto& m=midiWah[i];midiWahPositions[i].store(m.effective(),std::memory_order_relaxed);
        if(m.position>=0){if(srv::boardValue(b,srv::modularBoard)>.5f)b[srv::wahPos]=m.position;else t[srv::wahPosition]=m.position;}
    }
}
float SRVToneStudioAudioProcessor::value(const std::string& id)const{
    if(auto* p=parameters.getRawParameterValue(js(id)))return p->load(std::memory_order_relaxed);
    return 0;
}
void SRVToneStudioAudioProcessor::set(const std::string& id,float v){
    if(auto* p=parameters.getParameter(js(id))){auto normalized=p->convertTo0to1(v);if(p->getValue()!=normalized)p->setValueNotifyingHost(normalized);}
}
void SRVToneStudioAudioProcessor::setCurrentProgram(int index){
    if(index<0||index>=getNumPrograms())return;
    for(auto& c:nativeCC)c.store(-1);++midiEpoch;cancelLevelMatch();
    const auto p=srv::consoleProgramSettings(index);
    for(size_t i=0;i<srv::PerfCount;++i)set(srv::perfSpecs[i].id,p.performance[i]);
    for(size_t i=0;i<srv::MainCount;++i)set(srv::mainSpecs[i].id,p.main[i]);
    for(size_t i=0;i<srv::frontCount;++i)set(srv::frontId(i),p.front[i]);
    for(size_t i=0;i<srv::extraMask;++i)set(srv::boardId(-1,i),p.frontBoard[i]);
    for(int l=0;l<srv::laneCount;++l){
        for(size_t i=0;i<srv::CabCount;++i)set(srv::cabId(l,i),p.lanes[l].cabExtra[i]);
        for(size_t i=0;i<srv::FXCount;++i)set(srv::fxId(l,i),p.lanes[l].fx[i]);
        for(size_t i=0;i<srv::NamToneCount;++i)set(srv::namToneId(l,i),p.lanes[l].namTone[i]);
        for(size_t i=0;i<srv::BoardCount;++i)set(srv::boardId(l,i),i==srv::vibeInstall&&srv::vibeInstalled(p.lanes[l].board)?1.f:p.lanes[l].board[i]);
        for(size_t i=0;i<srv::CircuitCount;++i)set(srv::circuitId(l,i),p.lanes[l].circuit[i]);
        for(size_t i=0;i<srv::Count;++i)set(srv::laneId(l,i),p.lanes[l].tone[i]);
        for(size_t i=0;i<srv::MixCount;++i)set(srv::mixId(l,i),p.lanes[l].mix[i]);
    }
    for(size_t i=0;i<srv::InputCount;++i)set(srv::inputId(i),p.studio.pickup[i]);
    for(int a=0;a<2;++a)for(size_t i=0;i<srv::AuxCount;++i)set(srv::auxId(a,i),p.studio.aux[a][i]);
    for(int l=0;l<srv::laneCount;++l){for(int a=0;a<2;++a)set(srv::sendId(l,a),p.studio.sends[l][a]);
        set(srv::ampDetailId(l),p.studio.ampDetail[l]);set(srv::legacyPowerId(l),p.studio.legacyGlobalPower[l]);}
    for(int l=-1;l<srv::laneCount;++l)set(srv::tsDetailId(l),p.studio.tsDetail[l+1]);
    program.store(index);
}
const juce::String SRVToneStudioAudioProcessor::getProgramName(int index){
    return index>=0&&index<getNumPrograms()?juce::String(srv::programName(index)):juce::String();
}
void SRVToneStudioAudioProcessor::getStateInformation(juce::MemoryBlock& bytes){
    auto state=parameters.copyState();state.setProperty("schema",16,nullptr);state.setProperty("factoryBase",program.load(),nullptr);
    {std::lock_guard<std::mutex> lock(assetMutex);for(int l=0;l<srv::laneCount;++l){
        state.setProperty("namPath"+juce::String(l),namPath[l],nullptr);state.setProperty("irPath"+juce::String(l),irPath[l],nullptr);
        state.setProperty("irBPath"+juce::String(l),irBPath[l],nullptr);state.setProperty("namFull"+juce::String(l),namFullQuality[l],nullptr);
    }}
    if(auto xml=state.createXml())copyXmlToBinary(*xml,bytes);
}
bool SRVToneStudioAudioProcessor::restoreState(const void* data,int bytes){
    if(!data||bytes<=0||bytes>2*1024*1024)return false;
    auto xml=getXmlFromBinary(data,bytes);
    if(!xml||!xml->hasTagName(parameters.state.getType().toString()))return false;
    auto state=juce::ValueTree::fromXml(*xml);
    int schema=int(state.getProperty("schema",0));
    if(!state.isValid()||(schema!=2&&schema!=3&&schema!=4&&schema!=5&&schema!=6&&schema!=7&&schema!=8&&schema!=9&&schema!=10&&schema!=11&&schema!=12&&schema!=13&&schema!=14&&schema!=15&&schema!=16))return false;
    // Rebuild expected parameter children, treating missing values as defaults.
    // Old lane-A IDs are intentionally unchanged.
    auto migrated=parameters.copyState();
    for(int i=0;i<migrated.getNumChildren();++i){
        auto node=migrated.getChild(i);
        auto id=node.getProperty("id").toString();
        if(auto* param=parameters.getParameter(id)){
            auto old=state.getChildWithProperty("id",id);
            float v=param->convertFrom0to1(param->getDefaultValue());
            if(old.isValid()&&old.hasProperty("value")){
                const auto f=float(old.getProperty("value"));
                if(std::isfinite(f))v=param->convertFrom0to1(juce::jlimit(0.f,1.f,param->convertTo0to1(f)));
            }
            if(schema==2&&id=="rigMode")v=0;
            node.setProperty("value",v,nullptr);
        }
    }
    // Older sessions used a fixed optically modeled vibe at the board tail.
    // Install it (without altering any DSP setting) when restoring an active
    // old parameter, so its new standby switch cannot remove the equipment.
    for(int l=0;l<srv::laneCount;++l){
        auto installId=js(srv::boardId(l,srv::vibeInstall));
        auto oldInstall=state.getChildWithProperty("id",installId);
        auto on=migrated.getChildWithProperty("id",js(srv::boardId(l,srv::vibeOn)));
        if(!oldInstall.isValid()&&on.isValid()&&float(on.getProperty("value"))>.5f)
            migrated.getChildWithProperty("id",installId).setProperty("value",1.f,nullptr);
    }
    migrated.setProperty("schema",16,nullptr);
    int selected=juce::jlimit(0,schema==2?31:schema==3?43:schema==4?49:schema==5?75:getNumPrograms()-1,int(state.getProperty("factoryBase",0)));
    if(schema<6)selected=srv::migrateProgramId(selected);
    migrated.setProperty("factoryBase",selected,nullptr);
    for(auto& c:nativeCC)c.store(-1);++midiEpoch;cancelLevelMatch();
    parameters.replaceState(migrated);program.store(selected);
    {std::lock_guard<std::mutex> lock(assetMutex);for(int l=0;l<srv::laneCount;++l){
        namPath[l]=schema>=5?state.getProperty("namPath"+juce::String(l)).toString():juce::String();
        irPath[l]=schema>=5?state.getProperty("irPath"+juce::String(l)).toString():juce::String();
        irBPath[l]=schema>=6?state.getProperty("irBPath"+juce::String(l)).toString():juce::String();namFullQuality[l]=schema>=6&&bool(state.getProperty("namFull"+juce::String(l),false));
    }
    if(assetsPrepared)reloadAssetsLocked();else for(int l=0;l<srv::laneCount;++l){namInfo[l]=namPath[l].isNotEmpty()?"Waiting for audio rate":"";irInfo[l]=irPath[l].isNotEmpty()?"Waiting for audio rate":"";irBInfo[l]=irBPath[l].isNotEmpty()?"Waiting for audio rate":"";}
    }return true;
}
void SRVToneStudioAudioProcessor::setStateInformation(const void* data,int n){restoreState(data,n);}
juce::AudioProcessorEditor* SRVToneStudioAudioProcessor::createEditor(){return new SRVToneStudioAudioProcessorEditor(*this);}
#if !defined(SRV_NATIVE_APP)
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new SRVToneStudioAudioProcessor();}
#endif

void SRVToneStudioAudioProcessor::reloadAssetsLocked(){
    for(int l=0;l<srv::laneCount;++l){
        try{if(namPath[l].isNotEmpty()){juce::File f(namPath[l]);namSlot[l].publish(srv::local::loadNAM(f,modelRate,namFullQuality[l]));namInfo[l]=f.getFileName()+(namFullQuality[l]?" [Full]":" [Efficient]");}else {namSlot[l].publish(nullptr);namInfo[l]="No NAM loaded";}}
        catch(const std::exception& e){namSlot[l].publish(nullptr);namInfo[l]="NAM unavailable: "+juce::String(e.what());}
        for(int cab=0;cab<2;++cab){
            auto& slot=cab?irBSlot[l]:irSlot[l];auto& path=cab?irBPath[l]:irPath[l];auto& info=cab?irBInfo[l]:irInfo[l];
            try{if(path.isNotEmpty()){juce::File f(path);slot.publish(srv::local::loadIR(f,modelRate));info=f.getFileName();}else{slot.publish(nullptr);info="No IR loaded";}}
            catch(const std::exception& e){slot.publish(nullptr);info="IR unavailable: "+juce::String(e.what());}
        }
    }
}
juce::String SRVToneStudioAudioProcessor::loadLocal(int l,bool nam,const juce::File& f,int cab,bool fullQuality){
    cancelLevelMatch();
    if(l<0||l>=srv::laneCount||cab<0||cab>1)return "Invalid signal chain or cabinet";
    try{
        bool includesCab=false;
        {std::lock_guard<std::mutex> lock(assetMutex);
            if(nam){auto backend=srv::local::loadNAM(f,modelRate,fullQuality,&includesCab);namSlot[l].publish(std::move(backend));namPath[l]=f.getFullPathName();namFullQuality[l]=fullQuality;namInfo[l]=f.getFileName()+(fullQuality?" [Full]":" [Efficient]");}
            else{auto backend=srv::local::loadIR(f,modelRate);auto& slot=cab?irBSlot[l]:irSlot[l];slot.publish(std::move(backend));(cab?irBPath[l]:irPath[l])=f.getFullPathName();(cab?irBInfo[l]:irInfo[l])=f.getFileName();}
        }
        set("rigMode",1);set(srv::mixId(l,srv::enabled),1);
        if(nam){set(srv::fxId(l,srv::namCab),includesCab?1.f:0.f);set(srv::fxId(l,srv::namOn),1);}
        else if(cab){set(srv::cabId(l,srv::cabMode),1);set(srv::cabId(l,srv::secondIR),1);}
        else set(srv::fxId(l,srv::irOn),1);
        return juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l))+(nam?" NAM: ":cab?" cabinet B IR: ":" cabinet A IR: ")+f.getFileName();
    }catch(const std::exception& e){return "Load failed: "+juce::String(e.what());}
}
void SRVToneStudioAudioProcessor::clearLocal(int l,bool nam,int cab){
    cancelLevelMatch();
    if(l<0||l>=srv::laneCount||cab<0||cab>1)return;
    set(nam?srv::fxId(l,srv::namOn):cab?srv::cabId(l,srv::secondIR):srv::fxId(l,srv::irOn),0);
    std::lock_guard<std::mutex> lock(assetMutex);
    if(nam){namSlot[l].publish(nullptr);namPath[l].clear();namInfo[l]="No NAM loaded";namFullQuality[l]=false;}
    else{(cab?irBSlot[l]:irSlot[l]).publish(nullptr);(cab?irBPath[l]:irPath[l]).clear();(cab?irBInfo[l]:irInfo[l])="No IR loaded";}
}
juce::String SRVToneStudioAudioProcessor::localStatus(int l,bool nam,int cab){
    if(l<0||l>=srv::laneCount||cab<0||cab>1)return {};
    std::lock_guard<std::mutex> lock(assetMutex);
    const auto& s=nam?namInfo[l]:cab?irBInfo[l]:irInfo[l];return s.isEmpty()?(nam?"No NAM loaded":"No IR loaded"):s;
}
