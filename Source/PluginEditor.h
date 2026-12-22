#pragma once
#include "PluginProcessor.h"
#include "DeviceArt.h"
#include "AmpPhotoArt.h"
#include "LanePanelArt.h"
#include "CabPhotoArt.h"
#include "StudioRoomArt.h"
#include "PedalPhotoArt.h"
#include "RotaryPhotoArt.h"
#include "SignalFlowArt.h"
#include "PresetBrowserLayout.h"
class SRVToneStudioAudioProcessorEditor final : public juce::AudioProcessorEditor,private juce::Timer {
public:
    explicit SRVToneStudioAudioProcessorEditor(SRVToneStudioAudioProcessor&);
    ~SRVToneStudioAudioProcessorEditor()override;
    void paint(juce::Graphics&)override;
    void resized()override;
    void mouseDown(const juce::MouseEvent&)override;
    void mouseDrag(const juce::MouseEvent&)override;
    void mouseUp(const juce::MouseEvent&)override;
    void mouseWheelMove(const juce::MouseEvent&,const juce::MouseWheelDetails&)override;
private:
    struct Skin:juce::LookAndFeel_V4{
        Skin();
        srvPedal::Artwork pedalArt;
        void drawButtonBackground(juce::Graphics&,juce::Button&,const juce::Colour&,bool,bool) override;
        void drawButtonText(juce::Graphics&,juce::TextButton&,bool,bool) override;
        void drawRotarySlider(juce::Graphics&,int,int,int,int,float,float,float,juce::Slider&) override;
        void drawLinearSlider(juce::Graphics&,int,int,int,int,float,float,float,const juce::Slider::SliderStyle,juce::Slider&) override;
        juce::Font getComboBoxFont(juce::ComboBox& box) override{return juce::Font(juce::FontOptions(bool(box.getProperties().getWithDefault("srvEquipment",false))?10.f:12.f));}
        juce::Font getTextButtonFont(juce::TextButton&,int) override{return juce::Font(juce::FontOptions(12.f));}
        juce::Label* createSliderTextBox(juce::Slider& slider) override{
            auto* label=juce::LookAndFeel_V4::createSliderTextBox(slider);
            const bool equipment=bool(slider.getProperties().getWithDefault("srvEquipmentValue",false));
            label->setFont(juce::Font(juce::FontOptions(equipment?10.f:12.f)));
            if(equipment){label->setBorderSize(juce::BorderSize<int>(0));label->setMinimumHorizontalScale(.7f);
                label->setColour(juce::Label::backgroundColourId,juce::Colours::transparentBlack);
                label->setColour(juce::Label::outlineColourId,juce::Colours::transparentBlack);}
            return label;
        }
    };
    struct Footswitch final:juce::Button {
        bool rack=false;bool photoPad=false;juce::Colour photoInk{0xfff1e9d9};int family=-1;const srvPedal::Artwork* photoArt=nullptr;
        explicit Footswitch(juce::String name,bool rackStyle=false,int device=-1):Button(name),rack(rackStyle),family(device){setClickingTogglesState(true);setTooltip(name+" active / standby");}
        void paintButton(juce::Graphics&,bool,bool)override;
    };
    struct Control{
        juce::Label label;
        juce::Slider slider;
        juce::ComboBox combo;
        juce::TextButton button;
        juce::StringArray buttonChoices;
        std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> ba;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> sa;
        std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> ca;
        int group=0,lane=-1;std::string id;
        bool choice=false,linear=false,toggle=false;
    };
    SRVToneStudioAudioProcessor& proc;
    Skin skin;
    juce::ComboBox preset,bank;
    juce::Label compatibility;
    juce::TextButton favourite{"Favorite"},manage{"Manage"};
    juce::TextEditor search;
    juce::Array<juce::File> userFiles;
    juce::StringArray favourites;
    juce::File activeUser;
    srvBrowser::PresetSelection presetSelection;
    std::array<std::unique_ptr<Footswitch>,srv::uiDeviceCount> switches;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>,srv::uiDeviceCount> switchAttach;
    std::array<juce::Rectangle<int>,srv::uiDeviceCount> pedalCards{};
    juce::Rectangle<int> pedalFlowBounds{};
    std::array<juce::TextButton,srv::uiDeviceCount> movePrev,moveNext,removeDevice;
    juce::ComboBox insertDevice;
    juce::TextButton convertPedals{"Use independent pedals"};
    juce::TextButton chainPagePrev{"< Page"},chainPageNext{"Page >"};int chainPage=0;
    juce::Label chainHint,insertLabel;
    std::int64_t lastChain=-1;
    std::vector<int> visibleChain;
    srv::BoardValues currentBoard()const;
    srv::FxValues currentFX()const;
    srv::EffectOrder currentEffectOrder()const;
    int boardLane()const{return page==6?-1:lane;}
    int artVariant(int device)const;
    std::int64_t chainSignature()const;
    int installedFX()const;
    int activeLegacyGlobal()const;
    void convertBoardToIndependent();
    void ensureCustomBoard(int bl,int include=-1);
    void insertChainDevice(int,int variant=-1);
    void removeChainDevice(int);
    void moveChainDevice(int,int);
    void refreshChainMenu();
    void placeChainActions(int,juce::Rectangle<int>,bool);
    void layoutRack(juce::Rectangle<int>,bool);
    void layoutEquipmentControl(Control&,juce::Rectangle<int>,juce::Colour,int knob,bool treadle=false,bool printedLabel=false);
    void paintPedalFlow(juce::Graphics&);
    void paintChain(juce::Graphics&,bool);
    juce::Rectangle<int> masterRect;
    std::array<juce::Rectangle<int>,2> mainMeterRects{};
    std::array<float,2> mainMeters{};
    juce::TextButton mixerConsole{"Console"},mixerInput{"Input / Pickup"},mixerAux{"Aux Returns"},mixerRouting{"Routing"},mixerFlow{"Signal Flow"};
    juce::TextButton mixerLevels{"Levels / Feedback"},mixerMidi{"MIDI Wah"},matchLevels{"Match levels"},resetLevels{"Reset trims"};
    juce::Label modeledLoad,matchInfo;
    std::array<float,srv::laneCount> splitDisplay{},preTrimDisplay{};
    void setLevelTrim(int,float);
    int mixerView=0,dragDevice=-1,dropDevice=-1,chainDragPage=-1,chainDragLane=-1;
    void moveChainTo(int from,int to);
    void setMixerView(int);
    void endChainDrag();
    juce::Rectangle<int> chainHandle(int i) const;
    juce::TextButton save{"Save preset"},load{"Load preset"};
    juce::Label status,pickup,evidence,perfStatus,namLabel,irLabel,irBLabel;
    // JUCE ComboBox notifications are asynchronous. A timer must not write
    // the old ID over a pending selection before its onChange executes.
    struct ModelMenu : juce::ComboBox {
        int lastModel=-1;
        void syncModel(int id){
            if(isPopupActive()||id==lastModel)return;
            lastModel=id;setSelectedId(id,juce::dontSendNotification);
        }
        void invalidateModel(){lastModel=-1;}
    };
    std::array<ModelMenu,srv::laneCount> ampMenus;
    std::array<std::array<ModelMenu,2>,srv::laneCount> cabinetMenus;
    std::array<std::array<juce::TextButton,2>,2> micButtons;
    std::array<int,2> micFocus{{0,0}};
    std::array<juce::TextButton,7> modelButtons;
    std::array<juce::TextButton,7> tabs;
    std::array<juce::TextButton,srv::laneCount> laneButtons;
    std::vector<std::unique_ptr<Control>> controls;
    std::unique_ptr<juce::FileChooser> chooser;
    std::array<juce::Rectangle<int>,srv::laneCount> rigCards{},mixerRects{};
    std::array<juce::Rectangle<int>,4> groups{};
    std::array<juce::Rectangle<int>,2> cabArt{},cabPicture{},sideArt{};
    srvRoom::Renderer studioRoom;
    srvRotaryUi::Artwork rotaryArt;
    juce::TextButton rotaryGuidesButton{"Guides"};
    juce::Rectangle<float> rotaryPicture;
    bool rotaryDualLayout=false;
    struct RotaryFrameTimer final:juce::Timer{
        SRVToneStudioAudioProcessorEditor& owner;
        explicit RotaryFrameTimer(SRVToneStudioAudioProcessorEditor& e):owner(e){}
        void timerCallback()override{owner.updateRotaryFrame();}
    };
    RotaryFrameTimer rotaryFrameTimer{*this};
    void updateRotaryFrame();
    juce::Rectangle<int> rotaryCaption,rotaryTitle;
    int rotaryDragLane=-1,rotaryDragModel=-1,rotaryDragProgram=-1,rotaryDragSlot=-1;
    int lastRotaryModel=-1;bool lastRotarySplit=false,rotaryDragSplit=false;
    juce::Point<float> rotaryDragStart{};
    srvRotaryUi::MicPose rotaryDragPose{};
    bool rotarySeparate()const{return rotaryModel()==2&&proc.value(srv::circuitId(lane,srv::rotaryMicMode))>.5f;}
    bool rotaryMicSupported()const{return page==5&&!legacy()&&!fullRig()&&rotaryModel()>0;}
    int rotaryMicCount()const{return rotarySeparate()?2:1;}
    srvRotaryUi::MicPose rotaryMicPose(int i)const{
        auto v=[&](srv::CircuitParam p){return proc.value(srv::circuitId(lane,p));};
        const bool horn=i==1;
        return {int(v(horn?srv::rotaryHornMicType:srv::rotaryMicType)),v(horn?srv::rotaryHornAzimuth:srv::rotaryAzimuth),v(horn?srv::rotaryHornHeight:srv::rotaryHeight),
                horn?v(srv::rotaryHornDistance):mx(lane,srv::micDistance),rotarySeparate()?i:-1};
    }
    int rotaryMicHit(juce::Point<float> p)const{
        int found=-1;float best=23.f;
        for(int i=0;i<rotaryMicCount();++i){auto d=rotaryMicPoint(i).getDistanceFrom(p);if(d<best){best=d;found=i;}}
        return found;
    }
    int rotaryModel()const{return int(proc.value(srv::circuitId(lane,srv::rotaryCircuit)));}
    bool rotaryMicEditable()const{return rotaryMicSupported()&&rotaryGuidesButton.getToggleState()&&!rotaryPicture.isEmpty();}
    juce::Point<float> rotaryMicPoint(int i=0)const{const auto m=rotaryMicPose(i);return rotaryArt.micPoint(rotaryPicture,m.azimuth,m.height,m.slot);}
    void endRotaryDrag();
    juce::TextButton studioViewButton{"Studio"},precisionViewButton{"Precision"},roomGuidesButton{"Guides"};
    std::array<juce::TextButton,2> roomCabButtons;
    std::array<int,srv::laneCount> roomCabByLane{};
    bool roomView=true,dragRoom=false,dragRoomBaseDepth=false;
    int layoutRoomCab=-1,dragRoomModel=-1,dragRoomProgram=-1;
    juce::Rectangle<int> roomRect,roomCaption,roomSide;
    std::array<juce::Rectangle<int>,2> roomMicAreas{};
    srvRoom::Mic dragRoomInitial{};
    srvRoom::Point dragRoomStart{};
    int roomCab()const{return srvRoom::activeCab(cv(srv::cabMode)>.5f,roomCabByLane[lane]);}
    int vintageSelected(int l)const{int mc=int(proc.value(srv::circuitId(l,srv::midCenturyAmp)));if(mc>0)return 11+mc;int h=int(proc.value(srv::circuitId(l,srv::hendrixAmp)));return h>0?7+h:int(proc.value(srv::circuitId(l,srv::eraAmp)));}
    int laneCabinetModel(int l,int cab)const{int mc=int(proc.value(srv::cabId(l,cab?srv::midCenturyCabB:srv::midCenturyCabA)));if(mc>0)return 17+mc;int h=int(proc.value(srv::cabId(l,cab?srv::hendrixCabB:srv::hendrixCabA)));if(h>0)return 12+h;int e=int(proc.value(srv::cabId(l,cab?srv::eraCabB:srv::eraCabA)));return e>0?e+6:int(cab?proc.value(srv::cabId(l,srv::secondCab)):tone(l,srv::cabModel));}
    int cabinetModel(int cab)const{return laneCabinetModel(lane,cab);}
    srvRoom::Mic roomMic(int cab,int mic)const;
    std::array<srvRoom::MicGeometry,2> roomPoses(int cab)const;
    srvRoom::Point roomPoint(juce::Point<int>)const;
    void setRoomView(bool);
    void selectRoomCab(int);
    void beginMicDrag(int cab,int mic,bool distance);
    void layoutStudio(juce::Rectangle<int>);
    void paintStudio(juce::Graphics&);
    int dragCab=-1,dragMic=-1,dragLane=-1;bool dragDistance=false;
    std::array<std::string,3> dragIds{};
    int dragIdCount=0;
    void endMicDrag();
    void focusMic(int cab,int mic);
    std::string micXId(int l,int cab,int mic)const;
    juce::Point<float> micPoint(int cab,int mic)const;
    juce::Rectangle<float> micFrontArea(int cab)const;
    juce::Rectangle<float> micSideArea(int cab)const;
    bool nativeCabActive(int cab)const;
    int cabinetMicType(int cab,int mic)const;
    void selectCabinet(int targetLane,int cab,int id);
    std::array<float,srv::laneCount> meter{},rotorAngle{};
    std::array<srvRotaryUi::PhaseHold,srv::laneCount> rotaryDisplay{};
    float inputMeter=0,outputMeter=0,dspMeter=0,mixMeter=0;
    unsigned recentOverruns=0;
    int lastLegacyPedalArt=-1;
    int page=0,lane=0,lastProgram=-1,lastMode=-1,lastBoard=-1,lastAmp=-1,lastNam=-1,lastAmpUi=-1;
    juce::Rectangle<int> workspace,ioMeterIn,ioMeterOut,artRect,ampPowerArea;
    srvAmp::Geometry ampGeometry{};
    juce::Point<int> ampOrigin{};
    juce::Image ampImage,ampBackdrop;
    juce::ComboBox ampBackgroundMenu,cabBackgroundMenu;
    std::array<juce::Image,9> backgrounds;
    juce::Rectangle<int> ampScene;
    srvLanePanel::Artwork lanePanels;
    int ampImageAsset=-1;
    int ampUiModel()const{return srvAmp::uiModel(int(tone(lane,srv::ampModel)),namSelected(),sssSelected(lane),bbSelected(lane),vintageSelected(lane));}
    void selectPage(int);
    void selectLane(int);
    void rebuildControls();
    void addControl(const srv::Spec&,const std::string&,int group,int laneIndex=-1,bool linear=false,const char* label=nullptr);
    void refreshPreset();
    void refreshBrowser();
    void presetSelected();
    void toggleFavourite();
    void managePresets();
    bool loadUser(const juce::File&);
    bool saveUser(const juce::File&);
    juce::String presetKey() const;
    static juce::File presetFolder();
    static juce::File namPresetFolder();
    juce::File currentPresetFolder()const;
    static juce::String userKey(const juce::File&);
    static int userBank(const juce::File&);
    bool modular()const{return !legacy()&&(page==1||page==6)&&proc.value(srv::boardId(page==6?-1:lane,srv::modularBoard))>.5f;}
    bool sssSelected(int l)const{return tone(l,srv::ampModel)==5.f&&proc.value(srv::circuitId(l,srv::sss002Mode))>.5f;}
    bool bbSelected(int l)const{return tone(l,srv::ampModel)==7.f&&proc.value(srv::circuitId(l,srv::bbMode))>.5f;}
    int ampLayout()const{if(page==2&&!namSelected()&&bbSelected(lane))return 4;if(page==2&&!namSelected()&&sssSelected(lane))return 3;return !legacy()&&page==2&&!namSelected()&&(tone(lane,srv::ampModel)<1.5f||tone(lane,srv::ampModel)==6.f)?(proc.value(srv::circuitId(lane,srv::ampCircuit))>.5f?1:2):0;}
    void chooseFile(bool);
    void chooseLocal(bool,int cab=0,bool full=false,int target=-1);
    bool namSelected()const{return proc.value(srv::fxId(lane,srv::namOn))>.5f;}
    bool fullRig()const{return namSelected()&&proc.localReady(lane,true)&&proc.value(srv::fxId(lane,srv::namCab))>.5f;}
    bool irSelected(int cab)const{return (cab?proc.value(srv::cabId(lane,srv::secondIR)):proc.value(srv::fxId(lane,srv::irOn)))>.5f;}
    float cv(srv::CabParam p)const{return proc.value(srv::cabId(lane,p));}
    void syncModelControls();
    void timerCallback()override;
    void paintRig(juce::Graphics&);
    void paintWorkspace(juce::Graphics&);
    float tone(int l,srv::Param p)const{return proc.value(srv::laneId(l,p));}
    float mx(int l,srv::MixParam p)const{return proc.value(srv::mixId(l,p));}
    bool legacy()const{return proc.value("rigMode")<.5f;}
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SRVToneStudioAudioProcessorEditor)
};
