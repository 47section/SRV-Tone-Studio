#pragma once
#include <JuceHeader.h>
#include "../DSP/RigEngine.h"
#include <atomic>
#include "../DSP/MidiWah.h"
#include "LocalModels.h"

class SRVToneStudioAudioProcessor final : public juce::AudioProcessor {
public:
    SRVToneStudioAudioProcessor();
    ~SRVToneStudioAudioProcessor() override = default;
    void prepareToPlay(double,int) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported(const BusesLayout&) const override;
    void processBlock(juce::AudioBuffer<float>&,juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override{return true;}
    const juce::String getName() const override{return "Vintage Blues Tone Studio";}
    bool acceptsMidi() const override{return true;}
    bool producesMidi() const override{return false;}
    bool isMidiEffect() const override{return false;}
    double getTailLengthSeconds() const override{return 20.;}
    int getNumPrograms() override{return srv::programCount();}
    int getCurrentProgram() override{return program.load();}
    void setCurrentProgram(int) override;
    const juce::String getProgramName(int) override;
    void changeProgramName(int,const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*,int) override;
    bool restoreState(const void*,int);
    juce::AudioProcessorValueTreeState parameters;
    std::array<std::atomic<float>,2> mainOutputPeaks{};
    std::atomic<float> modeledInputK{1000};
    std::atomic<float> inputPeak{0},outputPeak{0},cpuPeak{0},preMixPeak{0},headroomMin{1};
    std::atomic<unsigned> overBudget{0};
    std::atomic<int> hostBlock{0};
    double hostRate()const noexcept{return deadlineRate.load();}
    juce::String loadLocal(int lane,bool nam,const juce::File& file,int cab=0,bool fullQuality=false);
    void clearLocal(int lane,bool nam,int cab=0);
    juce::String localStatus(int lane,bool nam,int cab=0);
    bool localReady(int lane,bool nam,int cab=0) const noexcept{return lane>=0&&lane<srv::laneCount&&cab>=0&&cab<2&&(nam?namSlot[lane].loaded():(cab?irBSlot[lane].loaded():irSlot[lane].loaded()));}
    bool stemAvailable(int lane)const noexcept{return lane>=0&&lane<srv::laneCount&&getChannelCountOfBus(false,lane+1)==2;}
    // Split input and pre-match output diagnostics. Level capture status:
    // 0 idle, 1 requested, 2 measuring, 3 ready, 4 invalid.
    std::array<std::atomic<float>,srv::laneCount> laneInputs{},lanePreFader{},matchTrims{};
    std::atomic<unsigned> matchMask{0};
    std::atomic<int> matchStatus{0};
    std::array<std::atomic<float>,5> midiWahPositions{};
    void beginLevelMatch() noexcept {matchStatus.store(1,std::memory_order_release);}
    void cancelLevelMatch() noexcept {matchStatus.store(0,std::memory_order_release);}
    void pushNativeMidiCC(int channel,int cc,int value) noexcept;
    std::array<std::atomic<float>,srv::laneCount> lanePeaks{},rotorRates{},rotorAngles{},hornRates{},hornAngles{};
    static juce::StringArray choices(const char*);
    float value(const std::string& id) const;
    void set(const std::string& id,float value);
private:
    srv::RigEngine engine;
    srv::LevelCapture matchCapture;
    std::array<srv::MidiWah,5> midiWah{};
    std::array<std::atomic<float>*,srv::midiSpecs.size()> rawMidi{};
    // One pending last CC per target; MIDI callback has no audio processing or allocation.
    std::array<std::atomic<int>,5> nativeCC{};
    std::atomic<unsigned> midiEpoch{0};
    unsigned lastMidiEpoch=0;
    void applyMidi(srv::RigSettings&,juce::MidiBuffer&) noexcept;
    std::atomic<int> program{49};
    std::array<std::atomic<float>*,srv::PerfCount> rawPerf{};
    std::array<std::array<std::atomic<float>*,srv::FXCount>,srv::laneCount> rawFx{};
    std::array<std::array<std::atomic<float>*,srv::NamToneCount>,srv::laneCount> rawNamTone{};
    std::array<std::array<std::atomic<float>*,srv::CabCount>,srv::laneCount> rawCab{};
    std::array<srv::external::Slot<srv::ExternalAmp>,srv::laneCount> namSlot;
    std::array<srv::external::Slot<srv::ExternalCabinet>,srv::laneCount> irSlot,irBSlot;
    std::mutex assetMutex;
    std::array<juce::String,srv::laneCount> namPath,irPath,namInfo,irInfo,irBPath,irBInfo;
    std::array<bool,srv::laneCount> namFullQuality{};
    double modelRate=48000;
    std::atomic<double> deadlineRate{48000};
    bool assetsPrepared=false;
    void reloadAssetsLocked();
    std::array<std::atomic<float>*,srv::MainCount> rawMain{};
    std::array<std::atomic<float>*,srv::frontCount> rawFront{};
    std::array<std::array<std::atomic<float>*,srv::Count>,srv::laneCount> rawTone{};
    std::array<std::array<std::atomic<float>*,srv::MixCount>,srv::laneCount> rawMix{};
    std::array<std::atomic<float>*,srv::BoardCount> rawGlobalBoard{};
    std::array<std::array<std::atomic<float>*,srv::BoardCount>,srv::laneCount> rawBoard{};
    std::array<std::array<std::atomic<float>*,srv::CircuitCount>,srv::laneCount> rawCircuit{};
    std::array<std::atomic<float>*,srv::InputCount> rawPickup{};
    std::array<std::array<std::atomic<float>*,srv::AuxCount>,2> rawAux{};
    std::array<std::array<std::atomic<float>*,2>,srv::laneCount> rawSends{};
    std::array<std::atomic<float>*,srv::laneCount> rawAmpDetail{};
    std::array<std::atomic<float>*,srv::laneCount+1> rawTSDetail{};
    std::array<std::atomic<float>*,4> rawLegacyPower{};
    static juce::AudioProcessorValueTreeState::ParameterLayout layout();
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SRVToneStudioAudioProcessor)
};
