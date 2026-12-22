#include "PluginEditor.h"
#include "PresetBrowserLayout.h"
namespace {
const juce::Colour back{0xff15191a},panel{0xff262b2b},line{0xff49504d},gold{0xffd5aa6d},cream{0xfff1e9d9},muted{0xffaeb6b0},green{0xff8fc29b};
constexpr const char* names[]{"Mixer","Signal Chain Pedals","Amplifier","Cabinet / Mic","Effects","Vibratone","Global Pedals"};
constexpr int tabOrder[]{0,6,1,2,3,5,4};
constexpr const char* effectNames[]{"Tremolo","Analog Delay","Reverb"};
const std::array<juce::Colour,13> pedalColors{juce::Colour(0xff414a49),juce::Colour(0xff985048),juce::Colour(0xff282c2c),juce::Colour(0xffb3a06a),juce::Colour(0xff794c37),juce::Colour(0xff425e7a),juce::Colour(0xff3b8053),juce::Colour(0xff287044),juce::Colour(0xff807246),juce::Colour(0xff245b43),juce::Colour(0xff313b46),juce::Colour(0xffd4c5a2),juce::Colour(0xff815b38)};
juce::String deviceName(int i){if(i==srv::vibeDevice)return "Uni-Vibe";int d=i%13;return juce::String(d==6?"TS808 Overdrive":d==7?"TS9 Overdrive":d==9?"TS10 Overdrive":srv::devices[size_t(d)].title);}

void labelStyle(juce::Label& l,juce::Colour c,int size){
 l.setColour(juce::Label::textColourId,c);l.setFont(juce::Font(juce::FontOptions(float(size))));l.setJustificationType(juce::Justification::centred);
}
juce::String choiceName(const srv::Spec& s,float x){auto a=SRVToneStudioAudioProcessor::choices(s.choices);return a[juce::jlimit(0,a.size()-1,juce::roundToInt(x))];}
void horizontalMeter(juce::Graphics& g,juce::Rectangle<int> r,float v){
 g.setColour(juce::Colour(0xff0a0e0d));g.fillRoundedRectangle(r.toFloat(),2);
 float db=20.f*std::log10(std::max(v,1.e-5f));
 g.setColour(v>.92f?gold:green);g.fillRoundedRectangle(r.withWidth(juce::roundToInt(r.getWidth()*juce::jlimit(0.f,1.f,(db+48)/48))).toFloat(),2);
}
}
SRVToneStudioAudioProcessorEditor::Skin::Skin(){
    setColour(juce::ComboBox::backgroundColourId,back);
    setColour(juce::ComboBox::outlineColourId,line);
    setColour(juce::ComboBox::textColourId,cream);
    setColour(juce::ComboBox::arrowColourId,gold);
    setColour(juce::PopupMenu::backgroundColourId,panel);
    setColour(juce::PopupMenu::textColourId,cream);
    setColour(juce::PopupMenu::highlightedBackgroundColourId,juce::Colour(0xff655038));
    setColour(juce::PopupMenu::highlightedTextColourId,cream);
    setColour(juce::TextButton::buttonColourId,panel);
    setColour(juce::TextButton::buttonOnColourId,juce::Colour(0xff705735));
    setColour(juce::TextButton::textColourOffId,cream);
    setColour(juce::TextButton::textColourOnId,cream);
    setColour(juce::Slider::textBoxTextColourId,cream);
    setColour(juce::Slider::textBoxBackgroundColourId,back);
    setColour(juce::Slider::textBoxOutlineColourId,line);
}
void SRVToneStudioAudioProcessorEditor::Skin::drawButtonBackground(juce::Graphics& g,juce::Button& b,const juce::Colour& colour,bool hover,bool down){
    if(bool(b.getProperties().getWithDefault("srvVibeMode",false))){
        const auto r=b.getLocalBounds().toFloat().reduced(.7f);
        g.setColour(juce::Colour(0xffc6c4b8).withAlpha(hover?.95f:.5f));g.drawRoundedRectangle(r,2.f,.8f);
        if(down){g.setColour(juce::Colours::white.withAlpha(.12f));g.fillRoundedRectangle(r,2.f);}return;
    }
    if(!bool(b.getProperties().getWithDefault("srvAmpToggle",false))){juce::LookAndFeel_V4::drawButtonBackground(g,b,colour,hover,down);return;}
    const float alpha=b.isEnabled()?1.f:.38f, cx=float(b.getWidth())*.30f,cy=float(b.getHeight())*.5f;
    const float r=juce::jmin(10.f,float(b.getHeight())*.32f);
    const juce::Rectangle<float> washer(cx-r,cy-r,r*2,r*2);
    g.setColour(juce::Colours::black.withAlpha(.55f*alpha));g.fillEllipse(washer.translated(0,1.8f).expanded(1.f));
    g.setGradientFill(juce::ColourGradient(juce::Colour(0xffefeee4).withAlpha(alpha),cx-r,cy-r,juce::Colour(0xff666662).withAlpha(alpha),cx+r,cy+r,false));g.fillEllipse(washer);
    juce::Path hex;for(int i=0;i<6;++i){float a=juce::MathConstants<float>::twoPi*float(i)/6.f;float x=cx+r*.76f*std::cos(a),y=cy+r*.76f*std::sin(a);if(i==0)hex.startNewSubPath(x,y);else hex.lineTo(x,y);}hex.closeSubPath();
    g.setColour(juce::Colour(0xff858681).withAlpha(alpha));g.fillPath(hex);g.setColour(juce::Colour(0xffe1ded2).withAlpha(alpha));g.strokePath(hex,juce::PathStrokeType(.8f));
    g.setColour(juce::Colour(0xff222322).withAlpha(alpha));g.fillEllipse(cx-4,cy-4,8,8);
    float dy=b.getToggleState()?-r*.94f:r*.94f; if(down)dy*=.65f;
    g.setColour(juce::Colour(0xff30312f).withAlpha(alpha));g.drawLine(cx,cy,cx+4,cy+dy,5.f);
    g.setGradientFill(juce::ColourGradient(juce::Colour(0xfff7f4e8).withAlpha(alpha),cx-2,cy,juce::Colour(0xff757774).withAlpha(alpha),cx+5,cy,false));g.drawLine(cx,cy,cx+3,cy+dy,3.7f);g.fillEllipse(cx+.5f,cy+dy-3,5,6);
    if(hover&&b.isEnabled()){g.setColour(juce::Colour(0xffe6c27b).withAlpha(.75f));g.drawEllipse(washer.expanded(2.f),1.f);}
}
void SRVToneStudioAudioProcessorEditor::Skin::drawButtonText(juce::Graphics& g,juce::TextButton& b,bool hover,bool down){
    if(bool(b.getProperties().getWithDefault("srvVibeMode",false))){
        srvArt::text(g,b.getButtonText(),b.getLocalBounds().toFloat().reduced(1.f),9.f,cream);return;
    }
    if(!bool(b.getProperties().getWithDefault("srvAmpToggle",false))){juce::LookAndFeel_V4::drawButtonText(g,b,hover,down);return;}
    const auto ink=juce::Colour(juce::uint32(int(b.getProperties().getWithDefault("srvAmpInk",int(0xffe9e4da)))));
    g.setColour(ink.withAlpha(b.isEnabled()?1.f:.45f));g.setFont(juce::Font(juce::FontOptions(10.f)));
    auto rect=b.getLocalBounds();rect.removeFromLeft(int(b.getWidth()*.46f));g.drawFittedText(b.getButtonText(),rect,juce::Justification::centred,2,.7f);
}
void SRVToneStudioAudioProcessorEditor::Skin::drawRotarySlider(juce::Graphics& g,int x,int y,int w,int h,float pos,float a,float b,juce::Slider& slider){
    const int pedalStyle=int(slider.getProperties().getWithDefault("srvPedalKnob",0));
    if(pedalStyle>0&&pedalArt.paintKnob(g,pedalStyle,juce::Rectangle<float>(float(x),float(y),float(w),float(h)),a+(b-a)*pos-juce::MathConstants<float>::twoPi,float(slider.getProperties().getWithDefault("srvEquipmentKnob",25.f))))return;
    const int ampStyle=int(slider.getProperties().getWithDefault("srvAmpKnob",0));
    if(ampStyle>0){
        // Exactly one active knob per real DSP parameter. Physical-style caps
        // and a moving pointer live on the photo's replacement faceplate.
        const float radius=std::min(20.f,std::max(5.f,(std::min(float(w),float(h))-13.f)*.5f));
        const auto center=juce::Point<float>(float(x)+float(w)*.5f,float(y)+float(h)*.5f);
        const auto disk=juce::Rectangle<float>(center.x-radius,center.y-radius,2.f*radius,2.f*radius);
        const bool goldCap=ampStyle==srvAmp::GoldKnob, chicken=ampStyle==srvAmp::Chickenhead;
        const auto tick=ampStyle==srvAmp::BlackKnob?cream:juce::Colour(0xff242521);
        const float alpha=slider.isEnabled()?1.f:.36f;
        for(int i=0;i<=10;++i){
            const float t=a+(b-a)*float(i)/10.f;
            const auto d=juce::Point<float>(std::sin(t),-std::cos(t));
            g.setColour(tick.withAlpha(alpha*(i%5==0?.9f:.52f)));
            g.drawLine({center+d*(radius+2.f),center+d*(radius+(i%5==0?7.f:5.f))},i%5==0?1.3f:.8f);
        }
        g.setColour(juce::Colours::black.withAlpha(.50f*alpha));g.fillEllipse(disk.expanded(1.8f).translated(0.f,2.f));
        g.setGradientFill(juce::ColourGradient(juce::Colour(0xff4e4d49).withAlpha(alpha),disk.getX(),disk.getY(),juce::Colour(0xff141517).withAlpha(alpha),disk.getRight(),disk.getBottom(),false));
        g.fillEllipse(disk);g.setColour(juce::Colour(0xff151617).withAlpha(alpha));g.drawEllipse(disk,1.1f);
        const float angle=a+(b-a)*pos;
        if(chicken){
            juce::Path p;p.startNewSubPath(0.f,-radius*.94f);p.lineTo(radius*.28f,-radius*.23f);p.lineTo(radius*.26f,radius*.64f);p.quadraticTo(0.f,radius*.84f,-radius*.26f,radius*.64f);p.lineTo(-radius*.28f,-radius*.23f);p.closeSubPath();
            auto transform=juce::AffineTransform::rotation(angle).translated(center.x,center.y);p.applyTransform(transform);
            g.setColour(juce::Colour(0xff594039).withAlpha(alpha));g.fillPath(p);g.setColour(juce::Colour(0xff9e7b68).withAlpha(alpha));g.strokePath(p,juce::PathStrokeType(1.f));
        }else {
            for(int i=0;i<24;++i){
                float t=float(i)*juce::MathConstants<float>::twoPi/24.f;auto d=juce::Point<float>(std::sin(t),std::cos(t));
                g.setColour(juce::Colour(0xff777770).withAlpha(.45f*alpha));g.drawLine({center+d*(radius*.82f),center+d*(radius*.96f)},.8f);
            }
            const auto cap=disk.reduced(radius*.33f);
            const auto top=goldCap?juce::Colour(0xffe7ce92):juce::Colour(0xffd2d1c8);
            const auto low=goldCap?juce::Colour(0xff897448):juce::Colour(0xff767a77);
            g.setGradientFill(juce::ColourGradient(top.withAlpha(alpha),cap.getX(),cap.getY(),low.withAlpha(alpha),cap.getRight(),cap.getBottom(),false));
            g.fillEllipse(cap);g.setColour(juce::Colour(0xff171a19).withAlpha(alpha));g.drawEllipse(cap,.9f);
        }
        auto d=juce::Point<float>(std::sin(angle),-std::cos(angle));
        g.setColour(cream.withAlpha(alpha));g.drawLine({center+d*(radius*.61f),center+d*(radius*.9f)},2.f);
        return;
    }
    const float radius=std::min(20.f,std::max(6.f,(std::min(float(w),float(h))-10.f)*.5f));
    const auto center=juce::Point<float>(float(x)+float(w)*.5f,float(y)+float(h)*.5f);
    const auto circ=juce::Rectangle<float>(center.x-radius,center.y-radius,radius*2,radius*2);
    auto outer=circ.expanded(5.0f);
    g.setColour(line);g.drawEllipse(outer,1.f);
    juce::Path track;track.addCentredArc(center.x,center.y,radius+4,radius+4,0,a,b,true);
    g.setColour(juce::Colour(0xff565b58));g.strokePath(track,juce::PathStrokeType(2.5f));
    const float angle=a+pos*(b-a);
    juce::Path value;value.addCentredArc(center.x,center.y,radius+4,radius+4,0,a,angle,true);
    g.setColour(gold);g.strokePath(value,juce::PathStrokeType(3.f));
    g.setGradientFill(juce::ColourGradient(juce::Colour(0xff4c5153),center.x,circ.getY(),
                                          juce::Colour(0xff202426),center.x,circ.getBottom(),false));
    g.fillEllipse(circ);g.setColour(juce::Colour(0xff141717));g.drawEllipse(circ,1.7f);
    const auto inner=circ.reduced(radius*.17f);
    g.setColour(juce::Colour(0xff33383a));g.drawEllipse(inner,1.2f);
    const auto start=center+juce::Point<float>(std::sin(angle),-std::cos(angle))*(radius*.52f);
    const auto end=center+juce::Point<float>(std::sin(angle),-std::cos(angle))*(radius*.88f);
    g.setColour(cream);g.drawLine({start,end},2.8f);
}

void SRVToneStudioAudioProcessorEditor::Skin::drawLinearSlider(juce::Graphics& g,int x,int y,int w,int h,float pos,float minPos,float maxPos,const juce::Slider::SliderStyle style,juce::Slider& slider){
    if(bool(slider.getProperties().getWithDefault("srvTreadle",false))){
        const float yy=juce::jlimit(float(y)+3.f,float(y+h)-3.f,pos);
        g.setColour(juce::Colour(0xffc8c0a9).withAlpha(.9f));g.drawHorizontalLine(int(yy),float(x+5),float(x+w-5));return;
    }
    const bool vertical=style==juce::Slider::LinearVertical;
    if(!vertical&&style!=juce::Slider::LinearHorizontal){
        juce::LookAndFeel_V4::drawLinearSlider(g,x,y,w,h,pos,minPos,maxPos,style,slider);return;
    }
    float cx=float(x)+float(w)*.5f,cy=float(y)+float(h)*.5f;
    auto track=vertical?juce::Rectangle<float>(cx-2.5f,float(y)+3.f,5.f,float(h)-6.f):juce::Rectangle<float>(float(x)+3.f,cy-2.5f,float(w)-6.f,5.f);
    g.setColour(juce::Colour(0xff101414));g.fillRoundedRectangle(track,2.5f);
    g.setColour(line);g.drawRoundedRectangle(track,2.5f,1.f);
    if(vertical){
        for(int j=0;j<=12;++j){float yy=track.getY()+track.getHeight()*float(j)/12.f;g.setColour(muted.withAlpha(j%3==0?.65f:.3f));g.drawLine(cx-14,yy,cx-7,yy,1.f);g.drawLine(cx+7,yy,cx+14,yy,1.f);}
    }else{
        for(int j=0;j<=4;++j){float xx=track.getX()+track.getWidth()*float(j)/4.f;g.setColour(muted.withAlpha(j==2?.8f:.3f));g.drawLine(xx,cy-7,xx,cy-4,1.f);}
    }
    auto cap=vertical?juce::Rectangle<float>(cx-15.f,pos-8.f,30.f,16.f):juce::Rectangle<float>(pos-7.f,cy-11.f,14.f,22.f);
    g.setColour(juce::Colours::black.withAlpha(.55f));g.fillRoundedRectangle(cap.translated(1.f,1.5f),3.f);
    g.setGradientFill(juce::ColourGradient(juce::Colour(0xffd0d5d0),cap.getX(),cap.getY(),juce::Colour(0xff737c7b),cap.getRight(),cap.getBottom(),false));
    g.fillRoundedRectangle(cap,3.f);g.setColour(juce::Colour(0xff303636));g.drawRoundedRectangle(cap,3.f,1.f);
    if(vertical)g.drawLine(cap.getX()+3.f,cap.getCentreY(),cap.getRight()-3.f,cap.getCentreY(),2.f);
    else g.drawLine(cap.getCentreX(),cap.getY()+3.f,cap.getCentreX(),cap.getBottom()-3.f,1.5f);
}

SRVToneStudioAudioProcessorEditor::SRVToneStudioAudioProcessorEditor(SRVToneStudioAudioProcessor& p):AudioProcessorEditor(&p),proc(p){
    setLookAndFeel(&skin);lanePanels.load();studioRoom.load();skin.pedalArt.load();
    {
        using namespace SRVStudioRoomImages;
        // Sparse stable IDs: artwork removed from these menus is no longer
        // embedded. Old preferences for unavailable images fall back to Original.
        backgrounds[1]=juce::ImageCache::getFromMemory(amp_background_1_jpg,amp_background_1_jpgSize);
        backgrounds[3]=juce::ImageCache::getFromMemory(amp_background_3_jpg,amp_background_3_jpgSize);
        backgrounds[7]=juce::ImageCache::getFromMemory(studio_original_jpg,studio_original_jpgSize);
        backgrounds[8]=juce::ImageCache::getFromMemory(studio_mirrored_jpg,studio_mirrored_jpgSize);
        constexpr const char* choices[]{"Original","Dark wood slats","","Natural wood studio","","","","Studio with rug","Symmetric studio"};
        for(auto* m:{&ampBackgroundMenu,&cabBackgroundMenu}){
            for(int id:(m==&ampBackgroundMenu?srvRoom::ampBackgroundIds:srvRoom::cabBackgroundIds))m->addItem(choices[id-1],id);m->setTooltip("Choose background artwork (visual only)");addAndMakeVisible(*m);m->setVisible(false);
        }
        auto preferences=presetFolder().getChildFile("appearance-v1.txt");juce::StringArray a;a.addLines(preferences.loadFileAsString());
        ampBackgroundMenu.setSelectedId(srvRoom::backgroundId(true,a.size()>0?a[0].getIntValue():1),juce::dontSendNotification);
        cabBackgroundMenu.setSelectedId(srvRoom::backgroundId(false,a.size()>1?a[1].getIntValue():1),juce::dontSendNotification);
        studioRoom.setBackground(backgrounds[juce::jlimit(0,8,cabBackgroundMenu.getSelectedId()-1)],cabBackgroundMenu.getSelectedId()-1);
        auto apply=[this]{studioRoom.setBackground(backgrounds[juce::jlimit(0,8,cabBackgroundMenu.getSelectedId()-1)],cabBackgroundMenu.getSelectedId()-1);presetFolder().getChildFile("appearance-v1.txt").replaceWithText(juce::String(ampBackgroundMenu.getSelectedId())+"\n"+juce::String(cabBackgroundMenu.getSelectedId()));repaint();};
        ampBackgroundMenu.onChange=apply;cabBackgroundMenu.onChange=apply;
    }
    setResizable(true,true);setResizeLimits(1200,950,1600,1200);setSize(1280,960);
    bank.addItem("Artists",srvBrowser::Artists);
    bank.addItem(srvBrowser::artistName(srvBrowser::StevieRayVaughan),srvBrowser::StevieRayVaughanBank);
    bank.addItem(srvBrowser::artistName(srvBrowser::EricClapton),srvBrowser::EricClaptonBank);
    bank.addItem(srvBrowser::artistName(srvBrowser::JimiHendrix),srvBrowser::JimiHendrixBank);
    bank.addSeparator();
    bank.addItem("User",srvBrowser::User);bank.addItem("NAM Captures",srvBrowser::NamCaptures);bank.addItem("Favorites",srvBrowser::Favorites);
    bank.setSelectedId(srvBrowser::Artists,juce::dontSendNotification);
    favourites.addLines(presetFolder().getChildFile("favorites.txt").loadFileAsString());favourites.removeEmptyStrings();
    preset.setTextWhenNothingSelected(juce::String());
    preset.setTextWhenNoChoicesAvailable("No matching presets");
    preset.setTooltip("Choose a preset. Blank on opening; the current audio rig is preserved.");
    preset.onChange=[this]{presetSelected();};
    bank.onChange=[this]{refreshBrowser();};
    search.setTextToShowWhenEmpty("Find preset",muted);search.onTextChange=[this]{refreshBrowser();};
    favourite.onClick=[this]{toggleFavourite();};manage.onClick=[this]{managePresets();};
    labelStyle(compatibility,muted,12);compatibility.setText("Original session (A only)",juce::dontSendNotification);addAndMakeVisible(compatibility);
    for(auto* c:{static_cast<juce::Component*>(&preset),static_cast<juce::Component*>(&save),static_cast<juce::Component*>(&load),static_cast<juce::Component*>(&status),static_cast<juce::Component*>(&pickup),static_cast<juce::Component*>(&bank),static_cast<juce::Component*>(&search),static_cast<juce::Component*>(&favourite),static_cast<juce::Component*>(&manage)})addAndMakeVisible(*c);
    for(auto* l:{&evidence,&perfStatus,&namLabel,&irLabel,&irBLabel}){labelStyle(*l,muted,12);l->setJustificationType(juce::Justification::centredLeft);addAndMakeVisible(*l);}
    for(int l=0;l<srv::laneCount;++l){
        auto& amp=ampMenus[l];auto base=SRVToneStudioAudioProcessor::choices(srv::specs[srv::ampModel].choices);
        std::array<juce::PopupMenu,4> menu;
        auto addAmp=[&](int id,int group,const juce::String& title){menu[group].addItem(id,title);};
        constexpr int baseGroups[]{0,0,0,2,1,2,0,1};
        for(int i=0;i<8;++i)addAmp(i+1,baseGroups[i],base[i]);
        addAmp(10,2,"Steel String Singer #002");addAmp(11,1,"Bluesbreaker 1962 (KT66 circuit)");
        constexpr int vintageGroups[]{0,1,0,0,1,0,1,0,1,1,1,0,3,3};
        for(int m=1;m<srv::vintage::ModelCount;++m)addAmp(11+m,vintageGroups[m],srv::vintage::name(m));
        constexpr const char* ampGroups[]{"American","British","Boutique","Specialty"};
        for(int i=0;i<4;++i)amp.getRootMenu()->addSubMenu(ampGroups[i],menu[i]); // ID 9 remains reserved for NAM

        amp.onChange=[this,l]{
            int id=ampMenus[l].getSelectedId();
            proc.cancelLevelMatch();if(legacy()&&(l!=0||id>=9)){ampMenus[l].invalidateModel();syncModelControls();return;}
            if(id<=0||id==9)return;
            if(id<=11){proc.set(srv::circuitId(l,srv::eraAmp),0);proc.set(srv::circuitId(l,srv::hendrixAmp),0);proc.set(srv::circuitId(l,srv::midCenturyAmp),0);}
            if(id>=12&&id<11+srv::vintage::ModelCount){
                proc.set("rigMode",1);proc.set(srv::mixId(l,srv::enabled),1);
                proc.set(srv::fxId(l,srv::namOn),0);proc.set(srv::circuitId(l,srv::bbMode),0);proc.set(srv::circuitId(l,srv::sss002Mode),0);
                proc.set(srv::circuitId(l,srv::eraAmp),id<=18?float(id-11):0.f);
                proc.set(srv::circuitId(l,srv::hendrixAmp),id>=19&&id<=22?float(id-18):0.f);
                proc.set(srv::circuitId(l,srv::midCenturyAmp),id>=23?float(id-22):0.f);
            }
            else if(id==11){proc.set("rigMode",1);proc.set(srv::mixId(l,srv::enabled),1);proc.set(srv::fxId(l,srv::namOn),0);proc.set(srv::circuitId(l,srv::sss002Mode),0);proc.set(srv::laneId(l,srv::ampModel),7);proc.set(srv::circuitId(l,srv::bbMode),1);}
            else if(id==10){proc.set("rigMode",1);proc.set(srv::circuitId(l,srv::bbMode),0);proc.set(srv::mixId(l,srv::enabled),1);proc.set(srv::fxId(l,srv::namOn),0);proc.set(srv::laneId(l,srv::ampModel),5);proc.set(srv::circuitId(l,srv::sss002Mode),1);}
            else if(id>0&&id<=8){proc.set(srv::circuitId(l,srv::bbMode),0);proc.set(srv::fxId(l,srv::namOn),0);proc.set(srv::circuitId(l,srv::sss002Mode),0);proc.set(srv::laneId(l,srv::ampModel),float(id-1));}
            if(id>0&&id!=9&&!legacy()&&(proc.value(srv::mixId(l,srv::enabled))<.5f||proc.value(srv::mixId(l,srv::mute))>.5f))
                status.setText("Amplifier selected; Signal Chain is off or muted in the Mixer.",juce::dontSendNotification);
            rebuildControls();
        };addAndMakeVisible(amp);
    }
    for(int l=0;l<srv::laneCount;++l)for(int cab=0;cab<2;++cab){
        auto& cb=cabinetMenus[l][cab];auto names=SRVToneStudioAudioProcessor::choices(srv::specs[srv::cabModel].choices);names.set(6,"Bypass");
        std::array<juce::PopupMenu,5> menu;
        constexpr int groups[]{0,0,2,0,1,3,4,1,0,2,1,2,0,1,1,1,2,0,0,0};
        for(int m=0;m<srv::nativeCabCount;++m)menu[groups[m]].addItem(m<7?m+1:m+2,m<7?names[m]:juce::String(srv::cabNames[m]));
        constexpr const char* captions[]{"American","British","High-power / JBL","Rotary","Bypass"};
        for(int i=0;i<5;++i)cb.getRootMenu()->addSubMenu(captions[i],menu[i]); // ID 8 reserved for IR

        cb.onChange=[this,l,cab]{selectCabinet(l,cab,cabinetMenus[l][cab].getSelectedId());};
        cb.setTooltip(juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l))+(cab?" cabinet B":" cabinet A"));
        addAndMakeVisible(cb);
    }
    for(int cab=0;cab<2;++cab)for(int mic=0;mic<2;++mic){
        auto& b=micButtons[cab][mic];b.setButtonText(mic?"Mic 2":"Mic 1");b.onClick=[this,cab,mic]{focusMic(cab,mic);};addAndMakeVisible(b);
    }
    studioViewButton.onClick=[this]{setRoomView(true);};
    precisionViewButton.onClick=[this]{setRoomView(false);};
    roomGuidesButton.setClickingTogglesState(true);roomGuidesButton.setToggleState(true,juce::dontSendNotification);
    roomGuidesButton.onClick=[this]{repaint();};roomGuidesButton.setTooltip("Show or hide microphone position and depth handles");
    for(auto* b:{&studioViewButton,&precisionViewButton,&roomGuidesButton})addAndMakeVisible(*b);
    for(int i=0;i<2;++i){auto& b=roomCabButtons[i];b.setButtonText(i?"Cabinet B":"Cabinet A");b.onClick=[this,i]{selectRoomCab(i);};addAndMakeVisible(b);}
    const char* buttonNames[]{"Load NAM","Load full NAM","Unload","Load IR","Unload","Load IR","Unload"};
    for(int i=0;i<7;++i){modelButtons[i].setButtonText(buttonNames[i]);modelButtons[i].onClick=[this,i]{if(i==0||i==1)chooseLocal(true,0,i==1);else if(i==3||i==5)chooseLocal(false,i==5);else{proc.clearLocal(lane,i==2,i==6);rebuildControls();}};addAndMakeVisible(modelButtons[i]);}
    labelStyle(status,muted,12);status.setJustificationType(juce::Justification::centredLeft);labelStyle(pickup,muted,12);
    status.setText(juce::String(),juce::dontSendNotification);
    save.setButtonText("Save as");load.setButtonText("Import");save.onClick=[this]{chooseFile(true);};load.onClick=[this]{chooseFile(false);};
    for(int i=0;i<int(tabs.size());++i){tabs[i].setButtonText(names[i]);tabs[i].onClick=[this,i]{selectPage(i);};addAndMakeVisible(tabs[i]);}
    for(int i=0;i<srv::laneCount;++i){laneButtons[i].setButtonText(juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+i)));laneButtons[i].onClick=[this,i]{selectLane(i);};addAndMakeVisible(laneButtons[i]);}
    insertDevice.setTextWhenNothingSelected("Add device +");
    insertDevice.onChange=[this]{const int id=insertDevice.getSelectedId();if(id>=100)insertChainDevice((id-100)/4,(id-100)%4);else if(id>0)insertChainDevice(id-1);};
    convertPedals.setTooltip("Convert this saved pedal configuration approximately; save your original preset first.");
    addAndMakeVisible(convertPedals);
    rotaryGuidesButton.setClickingTogglesState(true);rotaryGuidesButton.setToggleState(true,juce::dontSendNotification);
    rotaryGuidesButton.setTooltip("Show or hide microphone placement handle");
    rotaryGuidesButton.onClick=[this]{endRotaryDrag();repaint();};addAndMakeVisible(rotaryGuidesButton);
    rotaryArt.load();
    convertPedals.onClick=[this]{
        if(legacy()||modular()||(page!=1&&page!=6))return;
        const int savedPage=page,savedLane=lane,savedProgram=proc.getCurrentProgram();
        juce::PopupMenu confirm;confirm.addItem(1,"Convert current pedals (tone may change)");confirm.addItem(2,"Cancel");
        juce::Component::SafePointer<SRVToneStudioAudioProcessorEditor> safe(this);
        confirm.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&convertPedals),
            [safe,savedPage,savedLane,savedProgram](int result){
                if(result!=1||!safe||safe->page!=savedPage||safe->lane!=savedLane||
                   safe->proc.getCurrentProgram()!=savedProgram||safe->legacy()||safe->modular())return;
                safe->convertBoardToIndependent();safe->rebuildControls();
            });
    };
    addAndMakeVisible(insertDevice);labelStyle(insertLabel,cream,12);addAndMakeVisible(insertLabel);labelStyle(chainHint,muted,12);chainHint.setJustificationType(juce::Justification::centredLeft);addAndMakeVisible(chainHint);
    for(auto* b:{&chainPagePrev,&chainPageNext})addAndMakeVisible(*b);
    chainPagePrev.onClick=[this]{if(chainPage>0){--chainPage;rebuildControls();}};
    chainPageNext.onClick=[this]{if((chainPage+1)*srvPedal::pageCapacity<int(visibleChain.size())){++chainPage;rebuildControls();}};
    for(int i=0;i<srv::uiDeviceCount;++i){
        movePrev[i].setButtonText("<");moveNext[i].setButtonText(">");removeDevice[i].setButtonText("Remove");
        movePrev[i].setTooltip("Move earlier in the audio signal path");moveNext[i].setTooltip("Move later in the audio signal path");removeDevice[i].setTooltip("Remove from chain (settings retained)");
        movePrev[i].onClick=[this,i]{moveChainDevice(i,-1);};moveNext[i].onClick=[this,i]{moveChainDevice(i,1);};removeDevice[i].onClick=[this,i]{removeChainDevice(i);};
        for(auto* b:{&movePrev[i],&moveNext[i],&removeDevice[i]})addAndMakeVisible(*b);
    }
    mixerConsole.onClick=[this]{setMixerView(0);};mixerInput.onClick=[this]{setMixerView(1);};mixerAux.onClick=[this]{setMixerView(2);};mixerRouting.onClick=[this]{setMixerView(3);};mixerFlow.onClick=[this]{setMixerView(4);};
    mixerLevels.onClick=[this]{setMixerView(5);};mixerMidi.onClick=[this]{setMixerView(6);};
    for(auto* b:{&mixerConsole,&mixerInput,&mixerAux,&mixerRouting,&mixerFlow,&mixerLevels,&mixerMidi,&matchLevels,&resetLevels})addAndMakeVisible(*b);
    labelStyle(matchInfo,muted,13);addAndMakeVisible(matchInfo);matchInfo.setText("Optional fixed output matching; play the same passage through two or more chains.",juce::dontSendNotification);
    matchLevels.onClick=[this]{if(proc.matchStatus.load()!=0){proc.cancelLevelMatch();matchInfo.setText("Measurement cancelled; trims unchanged.",juce::dontSendNotification);}else{proc.beginLevelMatch();matchInfo.setText("Play guitar continuously for two seconds. Keep controls unchanged.",juce::dontSendNotification);}};
    resetLevels.onClick=[this]{proc.cancelLevelMatch();for(int l=0;l<srv::laneCount;++l)setLevelTrim(l,0);matchInfo.setText("All level trims reset to 0 dB.",juce::dontSendNotification);};
    labelStyle(modeledLoad,gold,14);addAndMakeVisible(modeledLoad);
    refreshPreset();selectPage(0);startTimerHz(24);
}
SRVToneStudioAudioProcessorEditor::~SRVToneStudioAudioProcessorEditor(){rotaryFrameTimer.stopTimer();stopTimer();endMicDrag();endRotaryDrag();chooser.reset();for(auto& a:switchAttach)a.reset();for(auto& b:switches)b.reset();controls.clear();setLookAndFeel(nullptr);}
juce::File SRVToneStudioAudioProcessorEditor::presetFolder(){
    // Keep the original data directory so existing user presets and favorites survive the rebrand.
    auto folder=juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory).getChildFile("SRV Tone Studio").getChildFile("Presets");
    folder.createDirectory();return folder;
}
juce::File SRVToneStudioAudioProcessorEditor::namPresetFolder(){auto f=presetFolder().getChildFile("NAM Captures");f.createDirectory();return f;}
juce::File SRVToneStudioAudioProcessorEditor::currentPresetFolder()const{
    for(int l=0;l<srv::laneCount;++l)if(proc.value(srv::fxId(l,srv::namOn))>.5f)return namPresetFolder();
    return presetFolder();
}
juce::String SRVToneStudioAudioProcessorEditor::userKey(const juce::File& f){
    return juce::String("user:")+(f.isAChildOf(namPresetFolder())?f.getRelativePathFrom(presetFolder()).replaceCharacter(juce::juce_wchar(92),'/'):f.getFileName());
}
int SRVToneStudioAudioProcessorEditor::userBank(const juce::File& f){return f.isAChildOf(namPresetFolder())?srvBrowser::NamCaptures:srvBrowser::User;}
void SRVToneStudioAudioProcessorEditor::setLevelTrim(int l,float value){
    const auto id=srv::circuitId(l,srv::chainLevelTrim);
    if(auto* p=proc.parameters.getParameter(juce::String(id))){p->beginChangeGesture();proc.set(id,value);p->endChangeGesture();}
}
juce::String SRVToneStudioAudioProcessorEditor::presetKey()const{
    return activeUser.existsAsFile()?userKey(activeUser):juce::String("factory:")+juce::String(srv::stableProgramId(proc.getCurrentProgram()));
}
void SRVToneStudioAudioProcessorEditor::refreshBrowser(){
    userFiles.clear();presetFolder().findChildFiles(userFiles,juce::File::findFiles,false,"*.srvtone");juce::Array<juce::File> captures;namPresetFolder().findChildFiles(captures,juce::File::findFiles,true,"*.srvtone");userFiles.addArray(captures);
    // Stable list ordering across editor instances.
    struct Sort {int compareElements(const juce::File& a,const juce::File& b)const{return a.getFileName().compareNatural(b.getFileName());}} sort;
    userFiles.sort(sort);
    preset.clear(juce::dontSendNotification);const auto q=search.getText().trim();
    auto visible=[&](juce::String name,juce::String key,juce::String artist){
        return (q.isEmpty()||name.containsIgnoreCase(q)||artist.containsIgnoreCase(q))
            &&(bank.getSelectedId()!=srvBrowser::Favorites||favourites.contains(key));
    };
    int selected=0;
    const int bankId=bank.getSelectedId();
    std::array<juce::PopupMenu,4> albums;
    std::array<juce::PopupMenu,3> originals;
    juce::PopupMenu user,namUser,researchedMenu,measuredMenu,srvArchive,claptonArchive,experiments;
    auto* root=preset.getRootMenu();
    juce::PopupMenu artists,srvArtist,claptonArtist,hendrixArtist,unclassified;
    std::array<juce::PopupMenu,6> claptonEras,hendrixEras;
    std::vector<int> browserOrder;
    for(int i=0;i<proc.getNumPrograms();++i)browserOrder.push_back(i);
    std::stable_sort(browserOrder.begin(),browserOrder.end(),[](int a,int b){
        const bool archivedA=srv::archivedProgram(a),archivedB=srv::archivedProgram(b);
        if(archivedA!=archivedB)return !archivedA;
        return srvBrowser::presentationOrder(a)<srvBrowser::presentationOrder(b);
    });
    for(int i:browserOrder){
        const auto meta=srvBrowser::factoryMetadata(i);
        const auto artist=meta.artist;
        // Unclassified entries remain reachable in the all/favorites banks,
        // but are not silently assigned to another artist.
        if(!srvBrowser::showsArtist(bankId,artist)&&
            !(artist==srvBrowser::UnknownArtist&&(bankId==srvBrowser::Artists||bankId==srvBrowser::Favorites)))continue;
        const bool archived=srv::archivedProgram(i);
        auto name=proc.getProgramName(i);
        if(archived)name+=" (archived)";
        if(!visible(name,"factory:"+juce::String(srv::stableProgramId(i)),srvBrowser::artistName(artist)))continue;
        const int menuId=srvBrowser::factoryMenuId(i);
        if(artist==srvBrowser::EricClapton){
            if(archived)claptonArchive.addItem(menuId,name);
            else if(srv::experimentalProgram(i))experiments.addItem(menuId,name);
            else claptonEras[srv::claptonEraIndex(meta.localIndex)].addItem(menuId,name);
        }else if(artist==srvBrowser::JimiHendrix)hendrixEras[srv::hendrixTones[size_t(meta.localIndex)].era].addItem(menuId,name);
        else if(artist==srvBrowser::UnknownArtist)unclassified.addItem(menuId,name);
        else if(archived)srvArchive.addItem(menuId,name);
        else if(meta.group==srvBrowser::MeasuredReference)measuredMenu.addItem(menuId,name);
        else if(meta.group==srvBrowser::ResearchedSong){int j=meta.localIndex;albums[j<8?0:j<15?1:j<20?2:3].addItem(menuId,name);}
        else originals[meta.group==srvBrowser::OriginalLive?0:meta.group==srvBrowser::AlternateRig?1:2].addItem(menuId,name);
        if(activeUser==juce::File()&&i==proc.getCurrentProgram())selected=menuId;
    }
    const int albumStarts[]{0,8,15,20};
    for(int i=0;i<4;++i)if(albums[i].getNumItems()>0)researchedMenu.addSubMenu(srv::researchAlbum(albumStarts[i]),albums[i]);
    if(researchedMenu.getNumItems()>0)srvArtist.addSubMenu("Researched songs",researchedMenu);
    const char* groupNames[]{"Live and signature tones","Alternate multi-amp rigs","Circuit rigs"};
    for(int i=0;i<3;++i)if(originals[i].getNumItems()>0)srvArtist.addSubMenu(groupNames[i],originals[i]);
    if(measuredMenu.getNumItems()>0)srvArtist.addSubMenu("Measured references",measuredMenu);
    if(srvArchive.getNumItems()>0)srvArtist.addSubMenu("Legacy archive (original versions)",srvArchive);
    // Archive entries remain searchable, favoritable and loadable by their
    // original IDs. Selecting them must not silently load the revised rig.
    if(srvArtist.getNumItems()>0)artists.addSubMenu(srvBrowser::artistName(srvBrowser::StevieRayVaughan),srvArtist);
    const int claptonStarts[]{0,2,6,11,12,15};
    for(int i=0;i<6;++i)if(claptonEras[i].getNumItems()>0)claptonArtist.addSubMenu(srv::claptonEra(claptonStarts[i]),claptonEras[i]);
    if(experiments.getNumItems()>0)claptonArtist.addSubMenu("Experiments (optional gear)",experiments);
    if(claptonArchive.getNumItems()>0)claptonArtist.addSubMenu("Legacy archive (original versions)",claptonArchive);
    if(claptonArtist.getNumItems()>0)artists.addSubMenu(srvBrowser::artistName(srvBrowser::EricClapton),claptonArtist);
    const int hendrixStarts[]{0,9,11,16,21,22};
    for(int i=0;i<6;++i)if(hendrixEras[i].getNumItems()>0)hendrixArtist.addSubMenu(srv::hendrixEraName(hendrixStarts[i]),hendrixEras[i]);
    if(hendrixArtist.getNumItems()>0)artists.addSubMenu(srvBrowser::artistName(srvBrowser::JimiHendrix),hendrixArtist);
    if(unclassified.getNumItems()>0)artists.addSubMenu("Unclassified",unclassified);
    if(artists.getNumItems()>0)root->addSubMenu("Artists",artists);
    if(srvBrowser::showsUsers(bankId)||bankId==srvBrowser::NamCaptures)for(int i=0;i<userFiles.size();++i){
        const auto& f=userFiles.getReference(i);auto name=f.getFileNameWithoutExtension();const bool nam=userBank(f)==srvBrowser::NamCaptures;
        if((bankId==srvBrowser::NamCaptures&&!nam)||(bankId==srvBrowser::User&&nam))continue;
        if(!visible(name,userKey(f),nam?"NAM Captures":""))continue;
        (nam?namUser:user).addItem(srvBrowser::userMenuBase+i,name);if(f==activeUser)selected=srvBrowser::userMenuBase+i;
    }
    if(user.getNumItems()>0)root->addSubMenu("User presets",user);
    if(namUser.getNumItems()>0)root->addSubMenu("NAM Captures",namUser);
    preset.setSelectedId(presetSelection.displayId(selected),juce::dontSendNotification);
    const bool isFavourite=favourites.contains(presetKey());
    favourite.setButtonText(isFavourite?"Favorited":"Favorite");
    favourite.setToggleState(isFavourite,juce::dontSendNotification);
    favourite.setTooltip(isFavourite?"Remove from favorites":"Add to favorites");
}
void SRVToneStudioAudioProcessorEditor::refreshPreset(){
    lastProgram=proc.getCurrentProgram();refreshBrowser();
    pickup.setText(juce::String("Pickup: ")+srv::programPickup(lastProgram),juce::dontSendNotification);
    const auto meta=srvBrowser::factoryMetadata(lastProgram);
    const auto* revision=srv::presetRevision(lastProgram);
    auto note=activeUser.existsAsFile()?juce::String("User preset"):meta.group==srvBrowser::ClaptonEra?juce::String(srv::claptonNote(meta.localIndex)):meta.group==srvBrowser::HendrixEra?juce::String(srv::hendrixNote(meta.localIndex)):meta.group==srvBrowser::MeasuredReference?juce::String("Matched NAM diagnostic; not verified SRV tone"):meta.group==srvBrowser::ResearchedSong?juce::String(srv::researchNote(meta.localIndex)):juce::String("Original tone interpretation (not verified track settings)");
    juce::String label=activeUser.existsAsFile()?"User preset":meta.group==srvBrowser::ClaptonEra?"Clapton era tone estimate":meta.group==srvBrowser::MeasuredReference?"NAM calibration reference":meta.group==srvBrowser::ResearchedSong?"Researched tone estimate":meta.group==srvBrowser::HendrixEra?"Hendrix era tone estimate":"Original tone estimate";
    if(!activeUser.existsAsFile()){
        if(srv::archivedProgram(lastProgram)){label="Archived original - unchanged audio";note+=" | Original program retained; compare with primary artist preset.";}
        else if(revision){
            if(revision->kind==srv::ChampSong){label="Champ 5F1 tone estimate";note="Champ 5F1 and American 1x8 Tweed interpretation; exact take and settings uncertain.";}
            else if(revision->kind==srv::ModernBoard){label="Modern rig - tone estimate";note="Independent pedalboard with circuit-family options; original legacy version retained for comparison.";}
            else if(revision->kind==srv::PhysicalRotary){label="Vibratone model - tone estimate";note+=" | Leslie 16 / Vibratone interpretation; original rotary preset retained.";}
            else {label="Level-calibrated tone estimate";note+=" | Output level calibrated with synthetic test signals; not a recording match.";}
        }else if(srv::experimentalProgram(lastProgram))label="Optional experiment - not track-verified";
    }
    evidence.setTooltip(note);
    evidence.setText(label,juce::dontSendNotification);

}
void SRVToneStudioAudioProcessorEditor::presetSelected(){
    const int id=preset.getSelectedId();if(id<=0||id==srvBrowser::researchNoticeMenuId)return;
    if(id==srvBrowser::openClaptonBank){
        bank.setSelectedId(srvBrowser::EricClaptonBank,juce::dontSendNotification);
        search.clear();refreshBrowser();return;
    }
    if(id>=srvBrowser::userMenuBase){const int i=id-srvBrowser::userMenuBase;if(i<userFiles.size()&&!loadUser(userFiles[i]))refreshBrowser();}
    else if(srvBrowser::isFactoryMenuId(id,proc.getNumPrograms())){activeUser=juce::File();proc.setCurrentProgram(id-1);presetSelection.explicitChoice();refreshPreset();rebuildControls();}
}
bool SRVToneStudioAudioProcessorEditor::loadUser(const juce::File& f){
    juce::MemoryBlock b;
    if(f.getSize()<=0||f.getSize()>2*1024*1024||!f.loadFileAsData(b)||!proc.restoreState(b.getData(),int(b.getSize()))){
        status.setText("Invalid or unsupported preset file.",juce::dontSendNotification);return false;
    }
    activeUser=f;presetSelection.explicitChoice();bank.setSelectedId(userBank(f),juce::dontSendNotification);refreshPreset();rebuildControls();status.setText("Loaded "+f.getFileNameWithoutExtension(),juce::dontSendNotification);return true;
}
bool SRVToneStudioAudioProcessorEditor::saveUser(const juce::File& f){
    juce::MemoryBlock b;proc.getStateInformation(b);
    if(!b.getSize()||!f.replaceWithData(b.getData(),b.getSize()))return false;
    activeUser=f;presetSelection.explicitChoice();bank.setSelectedId(userBank(f),juce::dontSendNotification);search.clear();refreshPreset();return true;
}
void SRVToneStudioAudioProcessorEditor::toggleFavourite(){
    auto key=presetKey();if(favourites.contains(key))favourites.removeString(key);else favourites.add(key);
    if(!presetFolder().getChildFile("favorites.txt").replaceWithText(favourites.joinIntoString("\n")))
        status.setText("Could not write favorites.",juce::dontSendNotification);
    refreshBrowser();
}
void SRVToneStudioAudioProcessorEditor::managePresets(){
    juce::PopupMenu menu;menu.addItem(1,"Update loaded user preset",activeUser.existsAsFile());menu.addItem(2,"Refresh preset library");
    menu.addItem(3,"Open preset folder");menu.addItem(4,"Export current rig");menu.addItem(5,"Open NAM Captures folder");
    juce::Component::SafePointer<SRVToneStudioAudioProcessorEditor> safe(this);
    menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&manage),[safe](int id){
        if(!safe)return;
        if(id==1&&safe->activeUser.existsAsFile()){const auto f=safe->activeUser;safe->status.setText(safe->saveUser(f)?"User preset updated.":"Save failed.",juce::dontSendNotification);}
        if(id==2)safe->refreshBrowser();
        if(id==3)presetFolder().startAsProcess();
        if(id==4)safe->chooseFile(true);if(id==5)namPresetFolder().startAsProcess();
    });
}
void SRVToneStudioAudioProcessorEditor::selectPage(int p){
    page=p;chainPage=0;
    // Navigation must not rewrite an imported original board.
    rebuildControls();
}
void SRVToneStudioAudioProcessorEditor::setMixerView(int v){mixerView=v;rebuildControls();}
void SRVToneStudioAudioProcessorEditor::endChainDrag(){dragDevice=dropDevice=chainDragPage=chainDragLane=-1;repaint();}
juce::Rectangle<int> SRVToneStudioAudioProcessorEditor::chainHandle(int i)const{
    return pedalCards[size_t(i)];
}
void SRVToneStudioAudioProcessorEditor::moveChainTo(int from,int to){
    if(from==to)return;
    auto commit=[&](const std::string& id,float value){
        if(auto* p=proc.parameters.getParameter(juce::String(id))){p->beginChangeGesture();proc.set(id,value);p->endChangeGesture();}
    };
    if(page==4&&from>=0&&from<3&&to>=0&&to<3){
        auto f=currentFX();if(!(installedFX()&(1<<from))||!(installedFX()&(1<<to)))return;
        auto o=srv::moveOrderItem(currentEffectOrder(),from,to);
        commit(srv::fxId(lane,srv::fxSequence),float(srv::encodeEffectOrder(o)));
        if(legacy())commit(srv::fxId(lane,srv::fxLegacyOrder),1.f);
    }else if(modular()&&from>=0&&from<(page==6?10:srv::uiDeviceCount)&&to>=0&&to<(page==6?10:srv::uiDeviceCount)){
        const int bl=boardLane();ensureCustomBoard(bl);auto v=currentBoard();
        if(!(srv::studioPedalMask(v)&(1<<from))||!(srv::studioPedalMask(v)&(1<<to)))return;
        auto o=srv::moveOrderItem(srv::studioPedalOrder(v),from,to);
        srv::setStudioPedalOrder(v,o);
        if(bl>=0)commit(srv::boardId(bl,srv::vibePos),v[srv::vibePos]);
        commit(srv::boardId(bl,srv::boardSequence),v[srv::boardSequence]);
        commit(srv::boardId(bl,srv::boardFullSequence),v[srv::boardFullSequence]);
        if(bl>=0){commit(srv::boardId(bl,srv::extraSequence),v[srv::extraSequence]);for(size_t p=srv::duplicatePos0;p<=srv::duplicatePos12;++p)commit(srv::boardId(bl,p),v[p]);}
    }else return;
    rebuildControls();
}
void SRVToneStudioAudioProcessorEditor::selectCabinet(int l,int cab,int id){
    if(l<0||l>=srv::laneCount||cab<0||cab>1||id<=0)return;
    if(legacy()&&(l!=0||cab!=0||id>=8)){cabinetMenus[l][cab].invalidateModel();syncModelControls();return;}
    if(l==lane&&fullRig()){cabinetMenus[l][cab].invalidateModel();syncModelControls();status.setText("Full-rig NAM: choose Amp only to use a separate cabinet or IR.",juce::dontSendNotification);return;}
    const auto selectIR=cab?srv::cabId(l,srv::secondIR):srv::fxId(l,srv::irOn);
    if(id==8)return;
    proc.cancelLevelMatch();
    if(id>=9&&id<=srv::nativeCabCount+1){
        if(cab)proc.set(srv::cabId(l,srv::cabMode),1);
        proc.set(selectIR,0);proc.set(srv::cabId(l,cab?srv::eraCabB:srv::eraCabA),id<=14?float(id-8):0.f);
        proc.set(srv::cabId(l,cab?srv::hendrixCabB:srv::hendrixCabA),id>=15&&id<=19?float(id-14):0.f);
        proc.set(srv::cabId(l,cab?srv::midCenturyCabB:srv::midCenturyCabA),id>=20?float(id-19):0.f);
    }else if(id<=7){
        proc.set(srv::cabId(l,cab?srv::midCenturyCabB:srv::midCenturyCabA),0);
        proc.set(srv::cabId(l,cab?srv::hendrixCabB:srv::hendrixCabA),0);
        proc.set(srv::cabId(l,cab?srv::eraCabB:srv::eraCabA),0);
        if(cab)proc.set(srv::cabId(l,srv::cabMode),1);
        proc.set(selectIR,0);
        proc.set(cab?srv::cabId(l,srv::secondCab):srv::laneId(l,srv::cabModel),float(id-1));
    }
    syncModelControls();repaint();
}
std::string SRVToneStudioAudioProcessorEditor::micXId(int l,int cab,int mic)const{
    return cab?srv::cabId(l,mic?srv::secondPos2:srv::secondPosition):mic?srv::cabId(l,srv::firstPos2):srv::laneId(l,srv::micPosition);
}
juce::Rectangle<float> SRVToneStudioAudioProcessorEditor::micFrontArea(int cab)const{
    auto r=cabArt[cab].toFloat().withTrimmedTop(18.f).reduced(11.f);
    float side=std::min(r.getWidth(),r.getHeight());return r.withSizeKeepingCentre(side,side);
}
juce::Rectangle<float> SRVToneStudioAudioProcessorEditor::micSideArea(int cab)const{
    return sideArt[cab].toFloat().withTrimmedTop(18.f).reduced(14.f,8.f);
}
juce::Point<float> SRVToneStudioAudioProcessorEditor::micPoint(int cab,int mic)const{
    auto r=micFrontArea(cab);auto axes=srv::micAxes[cab][mic];
    const float x=srv::signedMicX(proc.value(micXId(lane,cab,mic)),cv(axes.side)),y=cv(axes.y);
    return {r.getCentreX()+x*r.getWidth()*.005f,r.getCentreY()-y*r.getHeight()*.005f};
}
bool SRVToneStudioAudioProcessorEditor::nativeCabActive(int cab)const{
    return srvCabUi::nativeEditable(cv(srv::cabMode)>.5f,cab,fullRig(),irSelected(cab),cabinetModel(cab));
}
int SRVToneStudioAudioProcessorEditor::cabinetMicType(int cab,int mic)const{
    if(!cab&&!mic)return int(tone(lane,srv::microphone));
    return int(cv(cab?(mic?srv::secondMic2:srv::secondMic):srv::firstMic2));
}
srvRoom::Mic SRVToneStudioAudioProcessorEditor::roomMic(int cab,int mic)const{
    const auto a=srv::micAxes[cab][mic];
    return {cabinetMicType(cab,mic),srv::signedMicX(proc.value(micXId(lane,cab,mic)),cv(a.side)),cv(a.y),cv(a.distance)};
}
std::array<srvRoom::MicGeometry,2> SRVToneStudioAudioProcessorEditor::roomPoses(int cab)const{
    const auto c=srvRoom::cabinet(cabinetModel(cab));
    return {{srvRoom::microphone(c,roomMic(cab,0),0),srvRoom::microphone(c,roomMic(cab,1),1)}};
}
srvRoom::Point SRVToneStudioAudioProcessorEditor::roomPoint(juce::Point<int> p)const{
    return srvRoom::toDesign({roomRect.getX(),roomRect.getY(),roomRect.getWidth(),roomRect.getHeight()},{float(p.x),float(p.y)});
}
void SRVToneStudioAudioProcessorEditor::setRoomView(bool room){
    endMicDrag();roomView=room;resized();repaint();
}
void SRVToneStudioAudioProcessorEditor::selectRoomCab(int cab){
    if(page!=3||!roomView||!srvCabUi::enabled(cv(srv::cabMode)>.5f,cab))return;
    endMicDrag();roomCabByLane[lane]=cab;resized();repaint();
}
void SRVToneStudioAudioProcessorEditor::beginMicDrag(int cab,int m,bool distance){
    focusMic(cab,m);dragCab=cab;dragMic=m;dragLane=lane;dragDistance=distance;
    const auto axes=srv::micAxes[cab][m];
    if(distance){dragIds[0]=srv::cabId(lane,axes.distance);dragIdCount=1;}
    else{dragIds[0]=micXId(lane,cab,m);dragIds[1]=srv::cabId(lane,axes.side);dragIds[2]=srv::cabId(lane,axes.y);dragIdCount=3;}
    for(int i=0;i<dragIdCount;++i)if(auto* p=proc.parameters.getParameter(juce::String(dragIds[i])))p->beginChangeGesture();
}
void SRVToneStudioAudioProcessorEditor::focusMic(int cab,int mic){
    micFocus[cab]=mic;for(int m=0;m<2;++m)micButtons[cab][m].setToggleState(m==mic,juce::dontSendNotification);repaint();
}
void SRVToneStudioAudioProcessorEditor::endMicDrag(){
    for(int i=0;i<dragIdCount;++i)if(auto* p=proc.parameters.getParameter(juce::String(dragIds[i])))p->endChangeGesture();
    dragIdCount=0;dragCab=dragMic=dragLane=-1;dragDistance=false;dragRoom=false;dragRoomBaseDepth=false;dragRoomModel=dragRoomProgram=-1;
}
void SRVToneStudioAudioProcessorEditor::endRotaryDrag(){
    if(rotaryDragLane>=0)for(auto id:{rotaryDragSlot==1?srv::rotaryHornAzimuth:srv::rotaryAzimuth,rotaryDragSlot==1?srv::rotaryHornHeight:srv::rotaryHeight})
        if(auto* p=proc.parameters.getParameter(juce::String(srv::circuitId(rotaryDragLane,id))))p->endChangeGesture();
    rotaryDragLane=rotaryDragModel=rotaryDragProgram=rotaryDragSlot=-1;
}
void SRVToneStudioAudioProcessorEditor::mouseDown(const juce::MouseEvent& event){
    endMicDrag();endChainDrag();endRotaryDrag();
    const int rotorHit=rotaryMicEditable()?rotaryMicHit(event.getPosition().toFloat()):-1;
    if(event.mods.isLeftButtonDown()&&rotorHit>=0){
        rotaryDragLane=lane;rotaryDragModel=rotaryModel();rotaryDragProgram=proc.getCurrentProgram();
        rotaryDragSlot=rotorHit;rotaryDragSplit=rotarySeparate();rotaryDragStart=event.getPosition().toFloat();rotaryDragPose=rotaryMicPose(rotorHit);
        for(auto id:{rotorHit==1?srv::rotaryHornAzimuth:srv::rotaryAzimuth,rotorHit==1?srv::rotaryHornHeight:srv::rotaryHeight})
            if(auto* p=proc.parameters.getParameter(juce::String(srv::circuitId(lane,id))))p->beginChangeGesture();
        return;
    }
    if(event.mods.isLeftButtonDown()&&(modular()||page==4)){
        for(int i:visibleChain)if(chainHandle(i).contains(event.getPosition())){
            dragDevice=dropDevice=i;chainDragPage=page;chainDragLane=lane;repaint();return;
        }
    }
    if(page==2&&!legacy()&&event.mods.isLeftButtonDown()&&ampPowerArea.contains(event.getPosition())){
        if(auto* p=proc.parameters.getParameter(juce::String(srv::mixId(lane,srv::enabled)))){
            p->beginChangeGesture();proc.set(srv::mixId(lane,srv::enabled),mx(lane,srv::enabled)>.5f?0.f:1.f);p->endChangeGesture();
        }
        repaint();return;
    }
    if(page==3&&roomView&&event.mods.isLeftButtonDown()&&roomRect.contains(event.getPosition())){
        const int cab=roomCab();
        if(!nativeCabActive(cab))return;
        const auto point=roomPoint(event.getPosition());
        const auto poses=roomPoses(cab);
        const int base=roomGuidesButton.getToggleState()?srvRoom::hitDepth(poses,point,micFocus[cab]):-1;
        const int m=base>=0?base:srvRoom::hit(poses,point,micFocus[cab]);
        if(m<0)return;
        beginMicDrag(cab,m,base>=0||event.mods.isShiftDown());
        dragRoomBaseDepth=base>=0;
        dragRoom=true;dragRoomModel=cabinetModel(cab);dragRoomProgram=proc.getCurrentProgram();
        dragRoomInitial=roomMic(cab,m);dragRoomStart=point;
        return;
    }
    if(page==3&&!roomView&&event.mods.isLeftButtonDown())for(int cab=0;cab<2;++cab){
        bool front=cabArt[cab].contains(event.getPosition()),side=sideArt[cab].contains(event.getPosition());
        if((!front&&!side)||!nativeCabActive(cab))continue;
        int m=micFocus[cab];
        if(front){ // Selecting an unmistakably distinct handle changes the focus; coincident handles use the explicit buttons.
            const auto point=event.getPosition().toFloat();
            float a=micPoint(cab,0).getDistanceFrom(point),b=micPoint(cab,1).getDistanceFrom(point);
            if(a<14.f&&b>=14.f)m=0;else if(b<14.f&&a>=14.f)m=1;
        }else{m=event.getPosition().y<micSideArea(cab).getCentreY()?0:1;}
        beginMicDrag(cab,m,side);mouseDrag(event);return;
    }
    for(int i=0;i<srv::laneCount;++i){
        if(!rigCards[i].contains(event.getPosition()))continue;
        if(legacy()&&i!=0){status.setText("Original session: select a modern preset to use all four signal chains.",juce::dontSendNotification);return;}
        lane=i;auto r=rigCards[i].reduced(8);r.removeFromTop(26);auto head=r.removeFromTop(42);
        auto row=r.removeFromTop(38);auto pedalArea=row.removeFromLeft(32);
        if(head.contains(event.getPosition()))page=2;
        else if(pedalArea.contains(event.getPosition()))page=1;
        else if(!legacy()&&mx(lane,srv::rotaryRoute)>0&&row.removeFromRight(36).contains(event.getPosition()))page=5;
        else page=3;
        rebuildControls();return;
    }
}
void SRVToneStudioAudioProcessorEditor::mouseDrag(const juce::MouseEvent& event){
    if(rotaryDragLane>=0){
        if(!rotaryMicEditable()||lane!=rotaryDragLane||rotaryModel()!=rotaryDragModel||proc.getCurrentProgram()!=rotaryDragProgram||rotarySeparate()!=rotaryDragSplit){endRotaryDrag();return;}
        const auto delta=event.getPosition().toFloat()-rotaryDragStart;
        auto start=srvRotaryUi::micFor(rotaryDragPose.azimuth,rotaryDragPose.height,rotaryDragPose.slot);
        const auto v=srvRotaryUi::micValuesFor({start.x+delta.x/rotaryPicture.getWidth(),start.y+delta.y/rotaryPicture.getHeight()},rotaryDragPose.slot);
        proc.set(srv::circuitId(lane,rotaryDragSlot==1?srv::rotaryHornAzimuth:srv::rotaryAzimuth),std::round(v.x));
        proc.set(srv::circuitId(lane,rotaryDragSlot==1?srv::rotaryHornHeight:srv::rotaryHeight),std::round(v.y));
        repaint();return;
    }
    if(dragDevice>=0&&chainDragPage==page&&chainDragLane==lane){
        dropDevice=-1;for(int i:visibleChain)if(pedalCards[size_t(i)].contains(event.getPosition())){dropDevice=i;break;}
        repaint();return;
    }
    if(dragCab<0||dragLane!=lane||page!=3)return;
    if(!nativeCabActive(dragCab)){endMicDrag();return;}
    if(dragRoom){
        if(!roomView||roomCab()!=dragCab||cabinetModel(dragCab)!=dragRoomModel||proc.getCurrentProgram()!=dragRoomProgram){endMicDrag();return;}
        const auto point=roomPoint(event.getPosition());
        const srvRoom::Point delta{point.x-dragRoomStart.x,point.y-dragRoomStart.y};
        const auto m=dragRoomBaseDepth?srvRoom::dragBaseDepth(dragRoomInitial,delta.y):
            srvRoom::drag(dragRoomInitial,srvRoom::cabinet(dragRoomModel),delta,dragDistance);
        if(dragDistance)proc.set(dragIds[0],m.z);
        else{proc.set(dragIds[0],std::abs(m.x));proc.set(dragIds[1],m.x<0.f?0.f:1.f);proc.set(dragIds[2],m.y);}
        repaint();return;
    }
    if(dragDistance){
        auto r=micSideArea(dragCab);
        if(r.getWidth()>0)proc.set(dragIds[0],2.f+98.f*juce::jlimit(0.f,1.f,(float(event.getPosition().x)-r.getX())/r.getWidth()));
    }else{
        auto r=micFrontArea(dragCab);if(r.getWidth()<=0||r.getHeight()<=0)return;
        float x=juce::jlimit(-100.f,100.f,200.f*(float(event.getPosition().x)-r.getCentreX())/r.getWidth());
        float y=juce::jlimit(-100.f,100.f,200.f*(r.getCentreY()-float(event.getPosition().y))/r.getHeight());
        proc.set(dragIds[0],std::abs(x));proc.set(dragIds[1],x<0?0.f:1.f);proc.set(dragIds[2],y);
    }
    repaint();
}
void SRVToneStudioAudioProcessorEditor::mouseUp(const juce::MouseEvent& event){
    int from=dragDevice,to=-1;bool same=from>=0&&chainDragPage==page&&chainDragLane==lane;
    if(same)for(int i:visibleChain)if(pedalCards[size_t(i)].contains(event.getPosition())){to=i;break;}
    endChainDrag();endMicDrag();endRotaryDrag();if(same&&to>=0)moveChainTo(from,to);
}
void SRVToneStudioAudioProcessorEditor::mouseWheelMove(const juce::MouseEvent& event,const juce::MouseWheelDetails& wheel){
    const int rotorHit=rotaryMicEditable()?rotaryMicHit(event.getPosition().toFloat()):-1;
    if(rotorHit>=0&&wheel.deltaY!=0.f&&rotaryDragLane<0){
        const auto id=rotorHit==1?srv::circuitId(lane,srv::rotaryHornDistance):srv::mixId(lane,srv::micDistance);
        if(auto* p=proc.parameters.getParameter(juce::String(id))){p->beginChangeGesture();proc.set(id,std::clamp(proc.value(id)+(wheel.deltaY>0.f?-.02f:.02f),.08f,1.8f));p->endChangeGesture();}
        repaint();return;
    }
    if(page==3&&roomView&&roomRect.contains(event.getPosition())){
        if(dragCab>=0||wheel.deltaY==0.f)return;
        const int cab=roomCab();if(!nativeCabActive(cab))return;
        const auto poses=roomPoses(cab);const auto point=roomPoint(event.getPosition());
        const int base=roomGuidesButton.getToggleState()?srvRoom::hitDepth(poses,point,micFocus[cab]):-1;
        const int m=base>=0?base:srvRoom::hit(poses,point,micFocus[cab]);if(m<0)return;
        focusMic(cab,m);
        const auto id=srv::cabId(lane,srv::micAxes[cab][m].distance);
        const float distance=std::clamp(roomMic(cab,m).z+(wheel.deltaY>0.f?-2.f:2.f),2.f,100.f);
        if(auto* p=proc.parameters.getParameter(juce::String(id))){p->beginChangeGesture();proc.set(id,distance);p->endChangeGesture();}
        repaint();return;
    }
    juce::AudioProcessorEditor::mouseWheelMove(event,wheel);
}
void SRVToneStudioAudioProcessorEditor::selectLane(int l){
    endMicDrag();
    if(legacy()&&l!=0)return;
    lane=l;chainPage=0;rebuildControls();
}
void SRVToneStudioAudioProcessorEditor::addControl(const srv::Spec& s,const std::string& id,int g,int li,bool linear,const char* caption){
    auto c=std::make_unique<Control>();c->group=g;c->lane=li;c->id=id;c->choice=s.choices!=nullptr;c->linear=linear;
    labelStyle(c->label,cream,12);c->label.setText(caption?caption:s.name,juce::dontSendNotification);addAndMakeVisible(c->label);
    if(page==0&&mixerView==6){
        c->choice=true;c->linear=false;
        const bool channel=id==srv::midiSpecs[0].id;
        c->combo.addItem(channel?"Omni":"Off",1);
        for(int j=channel?1:0;j<=(channel?16:127);++j)c->combo.addItem(channel?("Channel "+juce::String(j)):("CC "+juce::String(j)),j+(channel?1:2));
        c->label.setText(channel?"MIDI channel":juce::String(s.name).upToFirstOccurrenceOf(" (",false,false),juce::dontSendNotification);
        addAndMakeVisible(c->combo);
        c->ca=std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(proc.parameters,juce::String(id),c->combo);
    }else if(page==0&&li>=0&&c->choice&&s.max==1.f){
        c->toggle=true;c->button.setClickingTogglesState(true);
        const bool power=id==srv::mixId(li,srv::enabled),mute=id==srv::mixId(li,srv::mute),solo=id==srv::mixId(li,srv::solo);
        c->button.setButtonText(power?"PWR":mute?"MUTE":solo?"SOLO":"POL");
        c->button.setTooltip(juce::String(s.name)+(power?" - power": " - toggle"));
        c->button.setColour(juce::TextButton::buttonColourId,juce::Colour(0xff23292b));
        c->button.setColour(juce::TextButton::buttonOnColourId,power?juce::Colour(0xff387951):mute?juce::Colour(0xff984139):solo?juce::Colour(0xff92703b):juce::Colour(0xff55778b));
        addAndMakeVisible(c->button);c->label.setVisible(false);
        c->ba=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(proc.parameters,juce::String(id),c->button);
    }else if(((page==2&&g==2)||(page==1&&g==srv::vibeDevice&&id==srv::boardId(lane,srv::vibeMode)))&&c->choice&&s.max==1.f){
        // Two-position hardware controls are live latching switches, not
        // decoration or duplicate parameter values.
        c->toggle=true;c->buttonChoices=SRVToneStudioAudioProcessor::choices(s.choices);
        c->button.setClickingTogglesState(true);
        c->button.setButtonText(c->buttonChoices[int(proc.value(id)>.5f)]);
        c->button.setColour(juce::TextButton::buttonColourId,juce::Colour(0xff202526));
        c->button.setColour(juce::TextButton::buttonOnColourId,juce::Colour(0xff796243));
        c->button.setTooltip(juce::String(s.name)+": click to switch");
        c->button.getProperties().set(page==2?"srvAmpToggle":"srvVibeMode",true);
        const int targetLane=lane;
        if(page==2){if(srvAmp::blackfaceModel(ampUiModel())){
            c->button.setTooltip(juce::String(s.name)+": click to switch (activates AB763 circuit if using original voicing)");
            c->button.onClick=[this,targetLane]{
                if(legacy())return;
                const auto circuit=srv::circuitId(targetLane,srv::ampCircuit);
                if(proc.value(circuit)<.5f){
                    if(auto* param=proc.parameters.getParameter(juce::String(circuit))){
                        param->beginChangeGesture();proc.set(circuit,1.f);param->endChangeGesture();
                    }
                    status.setText("AB763 circuit activated by amplifier switch.",juce::dontSendNotification);
                }
            };
        }}
        addAndMakeVisible(c->button);
        c->ba=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(proc.parameters,juce::String(id),c->button);
    }else if(c->choice){
        c->combo.addItemList(SRVToneStudioAudioProcessor::choices(s.choices),1);addAndMakeVisible(c->combo);
        c->ca=std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(proc.parameters,juce::String(id),c->combo);
    }else{
        const bool fader=page==0&&li>=0&&id==srv::mixId(li,srv::level);
        c->slider.setSliderStyle(fader?juce::Slider::LinearVertical:linear?juce::Slider::LinearHorizontal:juce::Slider::RotaryHorizontalVerticalDrag);
        c->slider.setTextBoxStyle(fader?juce::Slider::TextBoxBelow:linear?juce::Slider::TextBoxRight:juce::Slider::TextBoxBelow,false,linear&&!fader?48:64,19);
        c->slider.setColour(juce::Slider::trackColourId,gold);c->slider.setColour(juce::Slider::thumbColourId,cream);
        c->slider.setDoubleClickReturnValue(true,s.def);c->slider.setTextValueSuffix(s.unit[0]?juce::String(" ")+s.unit:juce::String());
        addAndMakeVisible(c->slider);c->sa=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(proc.parameters,juce::String(id),c->slider);
    }
    controls.push_back(std::move(c));
}
void SRVToneStudioAudioProcessorEditor::rebuildControls(){
    endMicDrag();endChainDrag();endRotaryDrag();for(auto& a:switchAttach)a.reset();for(auto& b:switches)b.reset();controls.clear();lastMode=legacy()?0:1;if(legacy())lane=0;
    compatibility.setVisible(legacy());
    if(legacy()&&page==6)page=1;
    visibleChain.clear();for(int i=0;i<srv::uiDeviceCount;++i){movePrev[i].setVisible(false);moveNext[i].setVisible(false);removeDevice[i].setVisible(false);}
    insertDevice.setVisible(false);insertLabel.setVisible(false);chainHint.setVisible(false);convertPedals.setVisible(false);chainPagePrev.setVisible(false);chainPageNext.setVisible(false);
    if(legacy()&&(mixerView==2||mixerView==5))mixerView=0;
    mixerConsole.setVisible(page==0);mixerInput.setVisible(page==0);mixerAux.setVisible(page==0);mixerRouting.setVisible(page==0);mixerFlow.setVisible(page==0);mixerAux.setEnabled(!legacy());
    mixerConsole.setToggleState(mixerView==0,juce::dontSendNotification);mixerInput.setToggleState(mixerView==1,juce::dontSendNotification);mixerAux.setToggleState(mixerView==2,juce::dontSendNotification);mixerRouting.setToggleState(mixerView==3,juce::dontSendNotification);mixerFlow.setToggleState(mixerView==4,juce::dontSendNotification);
    mixerLevels.setVisible(page==0);mixerMidi.setVisible(page==0);mixerLevels.setEnabled(!legacy());
    mixerLevels.setToggleState(mixerView==5,juce::dontSendNotification);mixerMidi.setToggleState(mixerView==6,juce::dontSendNotification);
    matchLevels.setVisible(page==0&&mixerView==5);resetLevels.setVisible(page==0&&mixerView==5);matchInfo.setVisible(page==0&&mixerView==5);
    modeledLoad.setVisible(page==0&&mixerView==1);
    ampBackgroundMenu.setVisible(page==2);cabBackgroundMenu.setVisible(page==3);
    for(int i=0;i<7;++i)modelButtons[i].setVisible(i<3?page==2:page==3);namLabel.setVisible(page==2);irLabel.setVisible(page==3);irBLabel.setVisible(page==3);for(int l=0;l<srv::laneCount;++l)ampMenus[l].setVisible(page==2&&l==lane);for(int l=0;l<srv::laneCount;++l)for(auto& cb:cabinetMenus[l])cb.setVisible(page==3&&l==lane);
    for(int cab=0;cab<2;++cab)for(int m=0;m<2;++m){micButtons[cab][m].setVisible(page==3);micButtons[cab][m].setToggleState(m==micFocus[cab],juce::dontSendNotification);}
    studioViewButton.setVisible(page==3);precisionViewButton.setVisible(page==3);rotaryGuidesButton.setVisible(page==5);
    roomGuidesButton.setVisible(page==3&&roomView);for(auto& b:roomCabButtons)b.setVisible(page==3&&roomView);
    lastBoard=modular()?1:0;lastAmp=ampLayout();lastNam=namSelected()?1:0;lastAmpUi=page==2?ampUiModel():-1;
    for(int i=0;i<int(tabs.size());++i){tabs[i].setToggleState(i==page,juce::dontSendNotification);tabs[i].setEnabled(i!=6||!legacy());}
    for(int i=0;i<srv::laneCount;++i){laneButtons[i].setToggleState(i==lane,juce::dontSendNotification);laneButtons[i].setEnabled(!legacy()||i==0);}
    auto t=[&](srv::Param p,int g=0,const char* label=nullptr){addControl(srv::specs[p],page==6?srv::frontId(p):srv::laneId(lane,p),g,-1,false,label);};
    auto e=[&](srv::MixParam p,int g=0){addControl(srv::mixSpecs[p],srv::mixId(lane,p),g);};
    auto f=[&](srv::FxParam p,int g=0){addControl(srv::fxSpecs[p],srv::fxId(lane,p),g);};
    auto sw=[&](int i,srv::FxParam p){switches[i]=std::make_unique<Footswitch>(srv::fxSpecs[p].name,page==4);addAndMakeVisible(*switches[i]);switchAttach[i]=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(proc.parameters,juce::String(srv::fxId(lane,p)),*switches[i]);};
    if(page==0){
        if(mixerView==5){
            for(int l=0;l<srv::laneCount;++l)for(size_t i=srv::chainLevelTrim;i<srv::CircuitCount;++i)
                addControl(srv::circuitSpecs[i],srv::circuitId(l,i),0,l,true);
        }else if(mixerView==6){
            for(const auto& spec:srv::midiSpecs)addControl(spec,spec.id,0,-1,true);
        }else if(mixerView==1){
            for(size_t i=0;i<srv::InputCount;++i)addControl(srv::inputSpecs[i],srv::inputId(i),0);
        }else if(mixerView==2){
            for(int a=0;a<2;++a){
                switches[a]=std::make_unique<Footswitch>(a?"Aux B power":"Aux A power",true);addAndMakeVisible(*switches[a]);
                switchAttach[a]=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(proc.parameters,juce::String(srv::auxId(a,srv::auxOn)),*switches[a]);
                for(size_t i=1;i<srv::AuxCount;++i)addControl(srv::auxSpecs[i],srv::auxId(a,i),a);
            }
        }else if(mixerView==3){
            for(int l=0;l<srv::laneCount;++l){
                addControl(srv::cabSpecs[srv::laneRoute],srv::cabId(l,srv::laneRoute),l,l);
#if defined(SRV_NATIVE_APP)
                controls.back()->combo.setEnabled(false);
#endif
            }
        }else if(mixerView==0){
            if(legacy())addControl(srv::specs[srv::output],srv::laneId(0,srv::output),0,0,true);
            else{
            for(int l=0;l<srv::laneCount;++l)
                for(auto p:{srv::enabled,srv::mute,srv::solo,srv::level,srv::pan,srv::polarity,srv::alignMs})
                    addControl(srv::mixSpecs[p],srv::mixId(l,p),0,l,!srv::mixSpecs[p].choices);
            for(int l=0;l<srv::laneCount;++l)for(int a=0;a<2;++a)addControl(srv::sendSpec,srv::sendId(l,a),a+1,l,true,a?"Send B":"Send A");
            for(int i=0;i<srv::PerfCount;++i)addControl(srv::perfSpecs[i],srv::perfSpecs[i].id,0,-1);
            }
            for(auto p:{srv::mainLeft,srv::mainRight,legacy()?srv::legacyMainLevel:srv::mainLevel})
                addControl(srv::mainSpecs[p],srv::mainSpecs[p].id,0,-1,true,p==srv::mainLeft?"Left":p==srv::mainRight?"Right":"Master");
        }
    }else if(page==1||page==6){
        if(page==1)skin.pedalArt.load();
        if(!legacy()){
            const int bl=boardLane();
            if(page==6)addControl(srv::mainSpecs[srv::frontOn],"frontOn",-1);
            if(modular()){
                const auto board=currentBoard();const int mask=srv::studioPedalMask(board);
                addControl(srv::specs[srv::input],page==6?srv::frontId(srv::input):srv::laneId(lane,srv::input),-1,-1,true);
                addControl(srv::detailSpec,srv::tsDetailId(bl),-1,-1,false,"TS circuit");
                for(int i:srv::studioPedalOrder(board))if(i<(page==6?10:srv::uiDeviceCount)&&(mask&(1<<i)))visibleChain.push_back(i);
                chainPage=std::clamp(chainPage,0,std::max(0,(int(visibleChain.size())-1)/srvPedal::pageCapacity));
                for(int i:visibleChain){
                    if(i==srv::vibeDevice){
                        switches[i]=std::make_unique<Footswitch>("Uni-Vibe",true);
                        addAndMakeVisible(*switches[i]);
                        switchAttach[i]=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(proc.parameters,juce::String(srv::boardId(bl,srv::vibeOn)),*switches[i]);
                        switches[i]->onClick=[this,bl]{proc.set(srv::boardId(bl,srv::vibeInstall),1.f);};
                        for(auto p:{srv::vibeVolume,srv::vibeDepth,srv::vibeMode,srv::vibeRate})
                            addControl(srv::boardSpecs[p],srv::boardId(bl,p),i,-1,false,p==srv::vibeVolume?"Volume":p==srv::vibeDepth?"Intensity":p==srv::vibeMode?"Mode":"Speed");
                        continue;
                    }
                    const auto d=srv::deviceDescription(i,page==1);
                    switches[i]=std::make_unique<Footswitch>(deviceName(i),page==6,i%13);
                    if(page==1)switches[i]->photoArt=&skin.pedalArt;
                    addAndMakeVisible(*switches[i]);
                    switchAttach[i]=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(proc.parameters,juce::String(srv::boardId(bl,d.on)),*switches[i]);
                    switches[i]->onClick=[this,bl,i]{ensureCustomBoard(bl,i);};
                    for(int j=0;j<d.count;++j){auto p=d.params[size_t(j)];addControl(srv::boardSpecs[p],srv::boardId(bl,p),i,-1,false,j<srv::devices[size_t(i%13)].count?srv::boardSpecs[srv::devices[size_t(i%13)].params[size_t(j)]].name:"Circuit");}
                }
                refreshChainMenu();lastChain=chainSignature();resized();repaint();return;
            }
            refreshChainMenu();convertPedals.setVisible(true);
            if(page==6)for(int i=0;i<4;++i)if(activeLegacyGlobal()&(1<<i)){
                switches[i]=std::make_unique<Footswitch>("Rack power",true);addAndMakeVisible(*switches[i]);
                switchAttach[i]=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(proc.parameters,juce::String(srv::legacyPowerId(i)),*switches[i]);
                switches[i]->onClick=[this]{if(proc.value("legacyRackMask")<0)proc.set("legacyRackMask",float(activeLegacyGlobal()));};
                removeDevice[i].setVisible(true);
            }
        }
        const int mask=page==6?activeLegacyGlobal():15;
        if(mask&1){t(srv::input,0);t(srv::gate,0);t(srv::compression,0);}
        if(mask&2){t(srv::wahMode,1);t(srv::wahPosition,1);t(srv::wahMix,1);}
        if(mask&4){t(srv::pedal,2);t(srv::pedalDrive,2);t(srv::pedalTone,2);t(srv::pedalLevel,2);}
        if(mask&8){t(srv::octave,3);t(srv::boost,3);}
    }else if(page==2){
        const int model=ampUiModel();
        const auto& photo=srvAmp::photo(model);
        const auto shellAsset=srvAmp::shell(model).asset;
        if(ampImageAsset!=int(shellAsset)){ampImage=srvAmp::loadShell(shellAsset);ampImageAsset=int(shellAsset);}
        // Groups: 0 physical rotary; 1 virtual/model option; 2 physical
        // selector; 3 virtual continuous trim (a small horizontal slider).
        // Keep the exact same IDs, range and automation attachments.
        if(model==srvAmp::Nam){
            for(size_t i=0;i<srv::NamToneCount;++i){
                addControl(srv::namToneSpecs[i],srv::namToneId(lane,i),0,-1,false);
                auto& c=*controls.back();c.label.setColour(juce::Label::textColourId,srvAmp::ink(photo.plate));
                c.slider.getProperties().set("srvAmpKnob",int(photo.knob));
                c.slider.setTooltip("Post-capture tone shaping, not a change to the learned amplifier. 0 dB restores the original capture.");
            }
        }else if(model==srvAmp::Bluesbreaker){
            auto bbKnob=[&](const srv::Spec& spec,const std::string& id,const char* name){
                addControl(spec,id,0,-1,false,name);
                auto& c=*controls.back();c.label.setColour(juce::Label::textColourId,srvAmp::ink(photo.plate));
                c.slider.getProperties().set("srvAmpKnob",int(photo.knob));
            };
            bbKnob(srv::specs[srv::drive],srv::laneId(lane,srv::drive),"Hi Treble");
            bbKnob(srv::circuitSpecs[srv::bbNormalVolume],srv::circuitId(lane,srv::bbNormalVolume),"Normal");
            for(auto p:{srv::treble,srv::mid,srv::bass,srv::presence})bbKnob(srv::specs[p],srv::laneId(lane,p),srv::specs[p].name);
            bbKnob(srv::circuitSpecs[srv::bbSpeed],srv::circuitId(lane,srv::bbSpeed),"Speed");
            bbKnob(srv::circuitSpecs[srv::bbIntensity],srv::circuitId(lane,srv::bbIntensity),"Intensity");
            addControl(srv::circuitSpecs[srv::bbJack],srv::circuitId(lane,srv::bbJack),1);
            addControl(srv::circuitSpecs[srv::bbBrightCap],srv::circuitId(lane,srv::bbBrightCap),2);
            controls.back()->label.setColour(juce::Label::textColourId,srvAmp::ink(photo.plate));
            addControl(srv::specs[srv::master],srv::laneId(lane,srv::master),3,-1,true,"Output trim");
            addControl(srv::specs[srv::sag],srv::laneId(lane,srv::sag),3,-1,true,"Sag trim");
            addControl(srv::specs[srv::bias],srv::laneId(lane,srv::bias),3,-1,true,"Bias trim");
        }else for(auto p:srvAmp::toneOrder)if(srvAmp::showToneParam(model,p)){
            const bool face=srvAmp::faceKnob(model,p);const char* title=nullptr;
            if(p==srv::drive)title=model==srvAmp::Boutique?"Gain":model==srvAmp::AC30?"Top Boost":srvAmp::british100(model)?"Hi Treble":"Volume";
            if(p==srv::master)title=model==srvAmp::Sss002?"Level":face?"Master":"Power trim";
            if(p==srv::presence&&!face)title="Response trim";
            if(p==srv::mid&&!face&&model==srvAmp::Vibro)title="Mid trim";
            if(model==srvAmp::AC30&&p==srv::presence)title="Cut";
            if(p==srv::sag)title="Sag trim";
            if(p==srv::bias)title="Bias trim";
            if(model==srvAmp::Silvertone1484){if(p==srv::drive)title="1 Vol";if(p==srv::treble)title="1 Treble";if(p==srv::bass)title="1 Bass";}
            addControl(srv::specs[p],srv::laneId(lane,p),face?0:3,-1,!face,title);
            auto& c=*controls.back();
            if(face){c.label.setColour(juce::Label::textColourId,srvAmp::ink(photo.plate));c.slider.getProperties().set("srvAmpKnob",int(photo.knob));}
        }
        if(srvAmp::british100(model)||model==srvAmp::AC30){
            addControl(srv::circuitSpecs[srv::eraNormalVolume],srv::circuitId(lane,srv::eraNormalVolume),0,-1,false,"Normal");
            controls.back()->label.setColour(juce::Label::textColourId,srvAmp::ink(photo.plate));controls.back()->slider.getProperties().set("srvAmpKnob",int(photo.knob));
        }
        if(model==srvAmp::Filmosound385||model==srvAmp::Silvertone1484){
            auto addFace=[&](srv::CircuitParam p){
                addControl(srv::circuitSpecs[p],srv::circuitId(lane,p),0,-1,false,p==srv::silverVol?"2 Vol":p==srv::silverBass?"2 Bass":p==srv::silverTreble?"2 Treble":nullptr);
                controls.back()->label.setColour(juce::Label::textColourId,srvAmp::ink(photo.plate));controls.back()->slider.getProperties().set("srvAmpKnob",int(photo.knob));
            };
            if(model==srvAmp::Filmosound385)addFace(srv::filmoTone);
            else for(auto p:{srv::silverVol,srv::silverTreble,srv::silverBass,srv::silverReverb,srv::silverSpeed,srv::silverDepth})addFace(p);
        }
        addControl(srv::boardSpecs[srv::idleGateDb],srv::boardId(lane,srv::idleGateDb),3,-1,true,"Idle gate");
        controls.back()->slider.setTooltip("Off at -100 dBFS. Raise threshold until idle hiss stops. Pre-cabinet, preserves delay/reverb tails.");
        controls.back()->slider.textFromValueFunction=[](double v){return v<=-99.5?juce::String("Off"):juce::String(int(v));};
        controls.back()->slider.valueFromTextFunction=[](const juce::String& t){return t.equalsIgnoreCase("Off")?-100.0:double(t.getIntValue());};
        auto circuit=[&](srv::CircuitParam p,int group){
            addControl(srv::circuitSpecs[p],srv::circuitId(lane,p),group);
            if(group==2)controls.back()->label.setColour(juce::Label::textColourId,srvAmp::ink(photo.plate));
        };
        if(model==srvAmp::Nam){
            f(srv::namCab,1);
        }else if(model>srvAmp::Bluesbreaker){
            if(srvAmp::british100(model)||model==srvAmp::AC30)circuit(srv::eraChannel,2);
            if(srvAmp::british100(model)||srvAmp::showman(model))circuit(srv::eraBright,2);
            if(model==srvAmp::Silvertone1484)circuit(srv::silverChannel,2);
            if(model!=srvAmp::Filmosound385)circuit(srv::eraLowInput,2);
            if(model==srvAmp::MusicMan)circuit(srv::eraHalfPower,2);
        }else if(model==srvAmp::Sss002){
            for(auto p:{srv::sssHigh,srv::sssLow,srv::sssJazz,srv::sssBright,srv::sssDeep,srv::sssAccent})circuit(p,2);
            addControl(srv::detailSpec,srv::ampDetailId(lane),1,-1,false,"Circuit detail");
        }else if(srvAmp::blackfaceModel(model)){
            circuit(srv::ampCircuit,1);
            addControl(srv::detailSpec,srv::ampDetailId(lane),1,-1,false,"Circuit detail");
            for(auto p:{srv::ampChannel,srv::ampBright,srv::ampInput})circuit(p,2);
        }
    }else if(page==3){
        studioRoom.load();
        auto c=[&](srv::CabParam p,int group,const char* name=nullptr,bool linear=false){addControl(srv::cabSpecs[p],srv::cabId(lane,p),group,-1,linear,name);};
        c(srv::cabMode,2);addControl(srv::fxSpecs[srv::namCab],srv::fxId(lane,srv::namCab),2,-1,false,"NAM routing");addControl(srv::mixSpecs[srv::enabled],srv::mixId(lane,srv::enabled),2,-1,false,"Signal Chain power");
        // Identical row slots on each cabinet: type, X side, X magnitude, Y, distance, then blend for Mic 2.
        for(int cab=0;cab<2;++cab){
            for(int mic=0;mic<2;++mic){
                const auto axes=srv::micAxes[cab][mic];const int group=cab*2+mic+3;
                if(!cab&&!mic)t(srv::microphone,group,"Mic 1 type");else c(cab?(mic?srv::secondMic2:srv::secondMic):srv::firstMic2,group,mic?"Mic 2 type":"Mic 1 type");
                c(axes.side,group,"X side");
                if(!cab&&!mic)t(srv::micPosition,group,"X offset");else c(cab?(mic?srv::secondPos2:srv::secondPosition):srv::firstPos2,group,"X offset");
                c(axes.y,group,"Y offset");c(axes.distance,group,"Distance");
                if(mic)c(cab?srv::secondBlend:srv::firstBlend,group,"Mic 2 blend");
            }
        }
        addControl(srv::specs[srv::cabLowCut],srv::laneId(lane,srv::cabLowCut),7,-1,true,"Shared low cut");
        addControl(srv::specs[srv::cabHighCut],srv::laneId(lane,srv::cabHighCut),7,-1,true,"Shared high cut");
        c(srv::secondLevel,8,"Cab B level",true);
    }else if(page==4){
        auto order=currentEffectOrder();const int mask=installedFX();
        for(int i:order)if(mask&(1<<i)){
            visibleChain.push_back(i);
            if(i==0){t(srv::tremolo,0);t(srv::tremoloRate,0);sw(0,srv::tremOn);}
            else if(i==1){t(srv::delay,1);t(srv::delayTime,1);t(srv::feedback,1);sw(1,srv::delayOn);}
            else {f(srv::spaceType,2);t(srv::reverbType,2,"Original type");t(srv::reverb,2,"Mix");t(srv::reverbDecay,2,"Decay");
                for(auto p:{srv::preDelay,srv::spaceSize,srv::spaceDamp,srv::spaceLow,srv::spaceHigh})f(p,2);sw(2,srv::reverbOn);}
        }
        addControl(srv::specs[srv::output],srv::laneId(lane,srv::output),-1,-1,true,"Output trim");
        refreshChainMenu();
    }else if(page==5){
        sw(3,srv::rotaryOn);
        if(legacy()){t(srv::rotary);t(srv::rotaryRate);}
        else{
            const bool split=rotarySeparate();
            auto rm=[&](srv::MixParam p,const char* label=nullptr){addControl(srv::mixSpecs[p],srv::mixId(lane,p),0,-1,split,label);};
            auto rc=[&](srv::CircuitParam p,const char* label=nullptr){addControl(srv::circuitSpecs[p],srv::circuitId(lane,p),0,-1,split,label);};
            rc(srv::rotaryCircuit);rm(srv::rotaryRoute);rm(srv::motorMode);
            addControl(srv::specs[srv::rotary],srv::laneId(lane,srv::rotary),0,-1,split,"Rotary mix");
            addControl(srv::specs[srv::rotaryRate],srv::laneId(lane,srv::rotaryRate),0,-1,split,"Custom rate");
            rm(srv::micAngle);rm(srv::stereoWidth);rm(srv::rotorDepth);rm(srv::crossLow);rm(srv::crossHigh);rm(srv::accel);rm(srv::decel);
            rc(srv::rotaryDirect);rc(srv::rotaryRoom);
            rm(srv::micDistance,split?"Drum distance":"Mic distance");
            rc(srv::rotaryAzimuth,split?"Drum azimuth":"Mic azimuth");
            rc(srv::rotaryHeight,split?"Drum height":"Mic height");
            if(rotaryModel()>0)rc(srv::rotaryMicType,split?"Drum microphone":"Microphone");
            if(rotaryModel()==2)rc(srv::rotaryMicMode);
            if(split){
                rc(srv::rotaryHornMicType);rc(srv::rotaryHornAzimuth);rc(srv::rotaryHornHeight);rc(srv::rotaryHornDistance);
                rc(srv::rotaryDrumLevel);rc(srv::rotaryHornLevel);rc(srv::rotaryDrumPan);rc(srv::rotaryHornPan);
            }
        }
    }
    lastChain=chainSignature();lastRotaryModel=rotaryModel();lastRotarySplit=rotarySeparate();syncModelControls();resized();repaint();
    // The fast timer is visual only, and only alive on the rotary page.
    if(page==5)rotaryFrameTimer.startTimerHz(60);else rotaryFrameTimer.stopTimer();
}
srv::BoardValues SRVToneStudioAudioProcessorEditor::currentBoard()const{
    auto v=srv::boardDefaults();for(size_t i=0;i<(boardLane()<0?size_t(srv::extraMask):size_t(srv::BoardCount));++i)v[i]=proc.value(srv::boardId(boardLane(),i));return v;
}
srv::FxValues SRVToneStudioAudioProcessorEditor::currentFX()const{
    srv::FxValues f{};for(size_t i=0;i<srv::FXCount;++i)f[i]=proc.value(srv::fxId(lane,i));return f;
}
srv::EffectOrder SRVToneStudioAudioProcessorEditor::currentEffectOrder()const{auto f=currentFX();return !legacy()||srv::fxValue(f,srv::fxLegacyOrder)>.5f?srv::effectOrder(f):srv::effectOrders[0];}
int SRVToneStudioAudioProcessorEditor::activeLegacyGlobal()const{
    const int stored=int(proc.value("legacyRackMask"));if(stored>=0)return stored;
    auto t=srv::defaults();for(size_t i=0;i<srv::frontCount;++i)t[i]=proc.value(srv::frontId(i));
    return srv::legacyGlobalConfiguredMask(t);
}
int SRVToneStudioAudioProcessorEditor::installedFX()const{
    return int(srv::fxValue(currentFX(),srv::fxMask));
}
int SRVToneStudioAudioProcessorEditor::artVariant(int device)const{
    if(device==srv::vibeDevice)return 0;int family=device%13;bool copy=device>=13;
    srv::BoardParam param=family==2?(copy?srv::copy_wahCircuit:srv::wahCircuit):family==3?(copy?srv::copy_octCircuit:srv::octCircuit):family==4?(copy?srv::copy_fuzzCircuit:srv::fuzzCircuit):family==5?(copy?srv::copy_siCircuit:srv::siCircuit):family==8?(copy?srv::copy_boostCircuit:srv::boostCircuit):srv::BoardCount;
    return param==srv::BoardCount?0:int(proc.value(srv::boardId(lane,param)));
}
std::int64_t SRVToneStudioAudioProcessorEditor::chainSignature()const{
    if(modular()){auto v=currentBoard();std::uint64_t hash=std::uint64_t(srv::studioPedalMask(v));for(int d:srv::studioPedalOrder(v))hash=hash*31u+std::uint64_t(d+1);if(page==1)for(int d=0;d<srv::laneDeviceCount;++d)hash=hash*7u+std::uint64_t(artVariant(d));return std::int64_t(hash&0x7fffffffffffffffULL);}
    if(page==4)return installedFX()*6+srv::encodeEffectOrder(currentEffectOrder());
    if(page==6&&!legacy())return activeLegacyGlobal();
    return -1;
}
void SRVToneStudioAudioProcessorEditor::convertBoardToIndependent(){
    const int bl=boardLane();auto saved=currentBoard();
    // Re-select the existing independent chain rather than overwrite its settings.
    if(srv::customBoard(saved)||srv::activePedalMask(saved)!=0){
        proc.set(srv::boardId(bl,srv::modularBoard),1);return;
    }
    srv::LaneSettings l; l.tone=srv::defaults();
    for(size_t i=0;i<srv::frontCount;++i)l.tone[i]=proc.value(bl<0?srv::frontId(i):srv::laneId(bl,i));
    if(bl<0){
        auto& t=l.tone;
        if(proc.value(srv::legacyPowerId(0))<.5f){t[srv::gate]=t[srv::compression]=0;}
        if(proc.value(srv::legacyPowerId(1))<.5f)t[srv::wahMode]=0;
        if(proc.value(srv::legacyPowerId(2))<.5f)t[srv::pedal]=0;
        if(proc.value(srv::legacyPowerId(3))<.5f)t[srv::octave]=t[srv::boost]=0;
    }
    srv::migratePedalsToBoard(l);auto& b=l.board;
    if(l.tone[srv::boost]>0){b[srv::boostLevel]=std::clamp((b[srv::boostOn]>.5f?b[srv::boostLevel]:0.f)+l.tone[srv::boost],0.f,18.f);b[srv::boostOn]=1;}
    b[srv::boardSequence]=float(srv::encodePedalOrder(srv::pedalOrder(b)));
    srv::setInstalledMask(b,srv::activePedalMask(b));b[srv::boardLayout]=1;
    for(size_t i=1;i<(bl<0?size_t(srv::extraMask):size_t(srv::idleGateDb));++i)proc.set(srv::boardId(bl,i),b[i]);
    proc.set(srv::boardId(bl,srv::modularBoard),1);
    status.setText("Independent pedals: original settings mapped approximately. Reload your original saved preset to restore its tone.",juce::dontSendNotification);
}
void SRVToneStudioAudioProcessorEditor::ensureCustomBoard(int bl,int include){
    auto v=currentBoard();
    if(srv::customBoard(v))return;
    srv::materializeBoard(v,include);
    proc.set(srv::boardId(bl,srv::boardSequence),v[srv::boardSequence]);
    proc.set(srv::boardId(bl,srv::boardMask),v[srv::boardMask]);
    if(bl>=0){proc.set(srv::boardId(bl,srv::extraMask),v[srv::extraMask]);proc.set(srv::boardId(bl,srv::duplicateMask),v[srv::duplicateMask]);}
    proc.set(srv::boardId(bl,srv::boardLayout),1.f);
}
void SRVToneStudioAudioProcessorEditor::insertChainDevice(int device,int variant){
    if(page==4&&device>=0&&device<3){
        auto f=currentFX();int mask=int(srv::fxValue(f,srv::fxMask));if(installedFX()&(1<<device))return;
        auto old=currentEffectOrder();srv::EffectOrder next{};int n=0;
        for(int i:old)if(i!=device)next[n++]=i;next[n]=device;
        proc.set(srv::fxId(lane,srv::fxSequence),float(srv::encodeEffectOrder(next)));if(legacy())proc.set(srv::fxId(lane,srv::fxLegacyOrder),1);
        constexpr srv::Param mixControls[]{srv::tremolo,srv::delay,srv::reverb};
        if(tone(lane,mixControls[device])<=0.f)proc.set(srv::laneId(lane,mixControls[device]),device==1?20.f:25.f);
        if(device==2&&tone(lane,srv::reverbType)==0&&srv::fxValue(f,srv::spaceType)==0)proc.set(srv::laneId(lane,srv::reverbType),1);
        proc.set(srv::fxId(lane,srv::fxMask),float(mask|(1<<device)));
        proc.set(srv::fxId(lane,size_t(device)),1.f);
    }else if(page==6&&!legacy()&&!modular()&&device>=0&&device<4){
        proc.set("legacyRackMask",float(activeLegacyGlobal()|(1<<device)));
        proc.set(srv::legacyPowerId(device),1);proc.set("frontOn",1);
    }else if(page==1&&modular()&&device==srv::vibeDevice){
        const int bl=boardLane();auto v=currentBoard();if(srv::vibeInstalled(v))return;
        ensureCustomBoard(bl);proc.set(srv::boardId(bl,srv::vibePos),0);proc.set(srv::boardId(bl,srv::vibeInstall),1);proc.set(srv::boardId(bl,srv::vibeOn),1);
        chainPage=std::max(0,int(visibleChain.size())/srvPedal::pageCapacity);
    }else if((page==1||page==6)&&!legacy()&&device>=0&&device<(page==6?10:srv::uiDeviceCount)){
        if(!modular())return; // Confirm conversion before installing independent devices.
        const int bl=boardLane();ensureCustomBoard(bl);
        auto v=currentBoard();const int active=srv::displayedPedalMask(v);
        if(active&(1<<device)){rebuildControls();return;}
        int mask=srv::displayedPedalMask(v);
        if(active||srv::vibeInstalled(v)){
            auto old=srv::studioPedalOrder(v);auto next=srv::moveOrderItem(old,device,old.back());
            srv::setStudioPedalOrder(v,next);
            if(bl>=0)proc.set(srv::boardId(bl,srv::vibePos),v[srv::vibePos]);
            proc.set(srv::boardId(bl,srv::boardSequence),v[srv::boardSequence]);
            proc.set(srv::boardId(bl,srv::boardFullSequence),v[srv::boardFullSequence]);
            if(bl>=0){proc.set(srv::boardId(bl,srv::extraSequence),v[srv::extraSequence]);for(size_t p=srv::duplicatePos0;p<=srv::duplicatePos12;++p)proc.set(srv::boardId(bl,p),v[p]);}
        }
        srv::setInstalledMask(v,mask|(1<<device));
        proc.set(srv::boardId(bl,srv::boardMask),v[srv::boardMask]);
        if(bl>=0){proc.set(srv::boardId(bl,srv::extraMask),v[srv::extraMask]);proc.set(srv::boardId(bl,srv::duplicateMask),v[srv::duplicateMask]);}
        if(bl>=0&&variant>=0){
            const int family=device%13;const bool copy=device>=13;
            if(family==2)proc.set(srv::boardId(bl,copy?srv::copy_wahCircuit:srv::wahCircuit),float(variant));
            if(family==4)proc.set(srv::boardId(bl,copy?srv::copy_fuzzCircuit:srv::fuzzCircuit),float(variant));
            if(family==8)proc.set(srv::boardId(bl,copy?srv::copy_boostCircuit:srv::boostCircuit),float(variant));
            if(family==3)proc.set(srv::boardId(bl,copy?srv::copy_octCircuit:srv::octCircuit),float(variant));
            if(family==5)proc.set(srv::boardId(bl,copy?srv::copy_siCircuit:srv::siCircuit),float(variant));
        }
        proc.set(srv::boardId(bl,srv::deviceDescription(device).on),1.f);
        if(page==6)proc.set("frontOn",1.f);else chainPage=std::max(0,int(visibleChain.size())/srvPedal::pageCapacity);
    }else return;
    rebuildControls();
}
void SRVToneStudioAudioProcessorEditor::removeChainDevice(int device){
    if(page==4&&device>=0&&device<3){
        auto f=currentFX();proc.set(srv::fxId(lane,srv::fxMask),float(int(srv::fxValue(f,srv::fxMask))&~(1<<device)));
        proc.set(srv::fxId(lane,size_t(device)),0);
    }else if(page==6&&!legacy()&&!modular()&&device>=0&&device<4){
        proc.set("legacyRackMask",float(activeLegacyGlobal()&~(1<<device)));
        proc.set(srv::legacyPowerId(device),0);
    }else if(page==1&&modular()&&device==srv::vibeDevice){
        const int bl=boardLane();proc.set(srv::boardId(bl,srv::vibeOn),0);proc.set(srv::boardId(bl,srv::vibeInstall),2);
        proc.set(srv::boardId(bl,srv::vibePos),0);
    }else if(modular()&&device>=0&&device<(page==6?10:srv::uiDeviceCount)){
        const int bl=boardLane();ensureCustomBoard(bl);
        auto v=currentBoard();srv::setInstalledMask(v,srv::displayedPedalMask(v)&~(1<<device));
        proc.set(srv::boardId(bl,srv::boardMask),v[srv::boardMask]);
        if(bl>=0){proc.set(srv::boardId(bl,srv::extraMask),v[srv::extraMask]);proc.set(srv::boardId(bl,srv::duplicateMask),v[srv::duplicateMask]);}
        proc.set(srv::boardId(bl,srv::deviceDescription(device).on),0);
    }else return;
    rebuildControls();
}
void SRVToneStudioAudioProcessorEditor::moveChainDevice(int device,int direction){
    auto it=std::find(visibleChain.begin(),visibleChain.end(),device);if(it==visibleChain.end())return;
    int j=int(it-visibleChain.begin())+direction;
    if(j>=0&&j<int(visibleChain.size()))moveChainTo(device,visibleChain[size_t(j)]);
}
void SRVToneStudioAudioProcessorEditor::refreshChainMenu(){
    insertDevice.clear(juce::dontSendNotification);insertDevice.setTextWhenNothingSelected(page==4?"Select effect":"Select pedal");
    insertLabel.setText(page==4?"Add effect":"Add pedal",juce::dontSendNotification);
    if(page==4){const int mask=installedFX();constexpr const char* groups[]{"Modulation","Delay","Reverb"};for(int i=0;i<3;++i)if(!(mask&(1<<i))){juce::PopupMenu sub;sub.addItem(i+1,effectNames[i]);insertDevice.getRootMenu()->addSubMenu(groups[i],sub);}}
    else if(page==6&&!modular()){
        static constexpr const char* names[]{"Input / Comp","Wah","Overdrive / Fuzz","Octave / Boost"};
        const int mask=activeLegacyGlobal();for(int i=0;i<4;++i)if(!(mask&(1<<i)))insertDevice.addItem(names[i],i+1);
        insertLabel.setText("Add rack module",juce::dontSendNotification);insertDevice.setTextWhenNothingSelected("Select module");
    }else {
        const int mask=modular()?srv::displayedPedalMask(currentBoard()):0;
        std::array<juce::PopupMenu,6> menu;
        constexpr int groups[]{0,0,1,2,2,2,3,3,4,3,3,3,3};
        for(int family=0;family<(page==6?10:13);++family){
            const int i=srv::freePedalSlot(mask,family,page==1);if(i<0)continue;
            auto& sub=menu[groups[family]];
            const bool period=page==1&&(family==2||family==3||family==4||family==5||family==8);
            if(!period){sub.addItem(i+1,deviceName(i));continue;}
            const char* wah[]{"Wah (original)","Clyde McCoy wah","V846 wah","Vintage Cry Baby"};
            const char* fuzz[]{"Germanium fuzz (original)","Fuzz Face Ge","Tone Bender MkII"};
            const char* boost[]{"Clean boost","Dallas Rangemaster"};
            const char* oct[]{"Octave fuzz (original)","Transformer Octavia 1967"};
            const char* si[]{"Silicon fuzz (original)","BC108 Fuzz Face"};
            const int count=family==2?4:family==4?3:2;
            for(int j=0;j<count;++j)sub.addItem(100+4*i+j,family==2?wah[j]:family==3?oct[j]:family==4?fuzz[j]:family==5?si[j]:boost[j]);
        }
        if(page==1&&modular()&&!srv::vibeInstalled(currentBoard()))menu[5].addItem(srv::vibeDevice+1,"Uni-Vibe");
        constexpr const char* groupNames[]{"Dynamics","Wah","Fuzz","Overdrive","Boost","Modulation"};
        for(int j=0;j<6;++j)if(menu[j].getNumItems()>0)insertDevice.getRootMenu()->addSubMenu(groupNames[j],menu[j]);

    }
    insertDevice.setEnabled(insertDevice.getNumItems()>0);insertDevice.setVisible(true);insertLabel.setVisible(true);chainHint.setVisible(true);
    if(page==1&&!modular()){
        insertDevice.setVisible(false);insertLabel.setVisible(false);
    }
    chainHint.setText(page==4||modular()?"Drag to reorder. Standby retains equipment. Remove to uninstall.":
        "Saved pedal settings retained. Use independent pedals to convert (tone may change).",juce::dontSendNotification);
    for(int i:visibleChain){
        const auto it=std::find(visibleChain.begin(),visibleChain.end(),i);const int position=int(it-visibleChain.begin());
        movePrev[i].setVisible(true);moveNext[i].setVisible(true);removeDevice[i].setVisible(true);
        movePrev[i].setEnabled(position>0);moveNext[i].setEnabled(position+1<int(visibleChain.size()));
    }
}
void SRVToneStudioAudioProcessorEditor::placeChainActions(int i,juce::Rectangle<int> r,bool rack){
    const int width=rack?26:24;
    movePrev[i].setBounds(r.removeFromLeft(width).reduced(1,1));
    moveNext[i].setBounds(r.removeFromLeft(width).reduced(1,1));
    removeDevice[i].setBounds(r.removeFromLeft(64).reduced(1,1));
}
void SRVToneStudioAudioProcessorEditor::layoutEquipmentControl(Control& c,juce::Rectangle<int> cell,juce::Colour ink,int knob,bool treadle,bool printedLabel){
    // Retain the entire live control and attachment: only its presentation
    // changes. Text values can still be clicked and typed.
    cell=cell.reduced(1,0);
    c.label.setColour(juce::Label::textColourId,ink);
    c.label.setFont(juce::Font(juce::FontOptions(10.f)));
    c.label.setBorderSize(juce::BorderSize<int>(0));c.label.setMinimumHorizontalScale(.7f);
    if(printedLabel)c.label.setBounds({});else c.label.setBounds(cell.removeFromTop(std::min(12,cell.getHeight()/3)));
    if(c.toggle){c.button.setBounds(cell.withSizeKeepingCentre(cell.getWidth(),std::min(22,cell.getHeight())));return;}
    if(c.choice){
        c.combo.getProperties().set("srvEquipment",true);
        c.combo.setColour(juce::ComboBox::backgroundColourId,juce::Colours::transparentBlack);
        c.combo.setColour(juce::ComboBox::outlineColourId,ink.withAlpha(.45f));
        c.combo.setColour(juce::ComboBox::textColourId,ink);
        c.combo.setColour(juce::ComboBox::arrowColourId,ink);
        c.combo.setBounds(cell.withSizeKeepingCentre(cell.getWidth(),std::min(20,cell.getHeight())));
        return;
    }
    c.slider.getProperties().set("srvEquipmentValue",true);
    c.slider.getProperties().set("srvEquipmentKnob",24.f);
    c.slider.getProperties().set("srvPedalKnob",knob);
    if(treadle){c.slider.setSliderStyle(juce::Slider::LinearVertical);c.slider.getProperties().set("srvTreadle",true);}
    else c.slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    c.slider.setColour(juce::Slider::textBoxBackgroundColourId,juce::Colours::transparentBlack);
    c.slider.setColour(juce::Slider::textBoxOutlineColourId,juce::Colours::transparentBlack);
    c.slider.setColour(juce::Slider::textBoxTextColourId,ink);
    // On narrow three-knob enclosures, the unit is in the tooltip rather
    // than overflowing the adjacent potentiometer.
    auto& props=c.slider.getProperties();
    if(!props.contains("srvEquipmentUnit"))props.set("srvEquipmentUnit",c.slider.getTextValueSuffix());
    const auto unit=props.getWithDefault("srvEquipmentUnit",juce::String()).toString();
    c.slider.setTextValueSuffix(cell.getWidth()<54?juce::String():unit);
    c.slider.setTooltip(c.label.getText()+unit+" (click value to edit)");
    c.slider.setTextBoxStyle(juce::Slider::TextBoxBelow,false,std::max(1,std::min(76,cell.getWidth())),std::min(13,cell.getHeight()/2));
    c.slider.setBounds(cell);
}
void SRVToneStudioAudioProcessorEditor::layoutRack(juce::Rectangle<int> body,bool fx){
    const int count=int(visibleChain.size());if(count==0)return;
    int cols=fx||count<=5?1:2,rows=(count+cols-1)/cols;
    const int rowH=std::min(fx?110:104,body.getHeight()/rows),colW=body.getWidth()/cols;
    for(int n=0;n<count;++n){
        int i=visibleChain[size_t(n)],col=n/rows,row=n%rows;
        pedalCards[size_t(i)]={body.getX()+col*colW+3,body.getY()+row*rowH+2,colW-6,rowH-5};
        const auto rack=pedalCards[size_t(i)];const auto p=rack.getPosition();
        placeChainActions(i,srvPedal::at(srvUi::photoRackActions(rack.getHeight()),p),true);
        if(switches[i])switches[i]->setBounds(srvArt::rackPowerBounds(pedalCards[size_t(i)]));
        std::vector<Control*> a;for(auto& c:controls)if(c->group==i)a.push_back(c.get());
        for(int j=0;j<int(a.size());++j)
            layoutEquipmentControl(*a[j],srvPedal::at(srvUi::photoRackCell(rack.getWidth(),rack.getHeight(),int(a.size()),j),p),cream,2);
    }
}
void SRVToneStudioAudioProcessorEditor::paintPedalFlow(juce::Graphics& g){
    if(pedalFlowBounds.isEmpty())return;
    const int first=chainPage*srvPedal::pageCapacity;
    const int n=std::min(srvPedal::pageCapacity,int(visibleChain.size())-first);
    if(n<=0)return;
    const auto origin=pedalFlowBounds.getPosition();
    std::array<srvUi::Rect,srvPedal::pageCapacity> cards{};
    for(int i=0;i<n;++i){
        auto r=pedalCards[size_t(visibleChain[size_t(first+i)])].translated(-origin.x,-origin.y);
        cards[i]={r.getX(),r.getY(),r.getWidth(),r.getHeight()};
    }
    const auto flow=srvPedal::cablePath(pedalFlowBounds.getWidth(),cards,n);
    const auto copper=juce::Colour(0xffc3aa74),rubber=juce::Colour(0xff151918);
    juce::Graphics::ScopedSaveState state(g);g.reduceClipRegion(pedalFlowBounds);
    for(int i=0;i<flow.count;++i){
        const auto& link=flow.links[i];juce::Path cable;
        auto point=[&](int k){return juce::Point<float>(float(origin.x+link.points[k].x),float(origin.y+link.points[k].y));};
        cable.startNewSubPath(point(0));for(int k=1;k<link.count;++k)cable.lineTo(point(k));
        g.setColour(rubber);g.strokePath(cable,juce::PathStrokeType(5.f,juce::PathStrokeType::curved,juce::PathStrokeType::rounded));
        g.setColour(copper);g.strokePath(cable,juce::PathStrokeType(1.8f,juce::PathStrokeType::curved,juce::PathStrokeType::rounded));
        const auto end=point(link.count-1);auto before=point(link.count-2);
        if(end.getDistanceFrom(before)>9.f)before=end+(before-end)*(9.f/end.getDistanceFrom(before));
        srvFlow::arrow(g,before.x,before.y,end.x,end.y,copper);
        if(i<n){
            // Number the input of each installed device, including standby,
            // so the logical path remains unambiguous across rows/pages.
            const auto bubble=juce::Rectangle<float>(end.x-19.f,end.y-9.f,17.f,18.f);
            g.setColour(rubber);g.fillRoundedRectangle(bubble,4.f);
            g.setColour(copper);g.drawRoundedRectangle(bubble,4.f,.8f);
            srvArt::text(g,juce::String(first+i+1),bubble,10.f,cream);
        }
    }
    const auto input=juce::Rectangle<float>(float(origin.x),float(origin.y+srvPedal::centerY(cards[0])-16),43.f,32.f);
    const auto output=juce::Rectangle<float>(float(pedalFlowBounds.getRight()-43),float(origin.y+srvPedal::centerY(cards[n-1])-16),43.f,32.f);
    const bool continued=first+n<int(visibleChain.size());
    srvArt::text(g,first==0?juce::String("INPUT"):juce::String("FROM P")+juce::String(chainPage),input,10.f,gold);
    srvArt::text(g,continued?juce::String("TO P")+juce::String(chainPage+2):juce::String("OUTPUT"),output,10.f,gold);
}
void SRVToneStudioAudioProcessorEditor::paintChain(juce::Graphics& g,bool rack){
    const bool fx=page==4;
    if(visibleChain.empty()){
        srvArt::text(g,fx?"No post-cabinet effects. Choose Add effect.":"Empty pedal chain. Choose Add pedal.",workspace.toFloat().reduced(30),16,cream);return;
    }
    if(!rack&&page==1)paintPedalFlow(g);
    for(size_t n=0;n<visibleChain.size();++n){
        const int i=visibleChain[n];auto r=pedalCards[size_t(i)].toFloat();if(r.isEmpty())continue;
        auto c=fx?(i==0?juce::Colour(0xff355359):i==1?juce::Colour(0xff755643):juce::Colour(0xff474f6b)):pedalColors[size_t(i%13)];
        auto name=fx?juce::String(effectNames[i]):deviceName(i);
        if(!rack&&!fx&&i!=srv::vibeDevice){
            const int family=i%13;const bool copy=i>=13;
            const int variant=family==2?int(proc.value(srv::boardId(lane,copy?srv::copy_wahCircuit:srv::wahCircuit))):family==4?int(proc.value(srv::boardId(lane,copy?srv::copy_fuzzCircuit:srv::fuzzCircuit))):family==8?int(proc.value(srv::boardId(lane,copy?srv::copy_boostCircuit:srv::boostCircuit))):family==3?int(proc.value(srv::boardId(lane,copy?srv::copy_octCircuit:srv::octCircuit))):family==5?int(proc.value(srv::boardId(lane,copy?srv::copy_siCircuit:srv::siCircuit))):0;
            if(variant>0){const char* n=family==2?(variant==1?"Clyde McCoy":variant==2?"V846 Wah":"Vintage Cry Baby"):family==4?(variant==1?"Fuzz Face Ge":"Tone Bender MkII"):family==3?"Octavia 1967":family==5?"BC108 Fuzz Face":"Rangemaster";name=juce::String(n);}
        }
        if(rack){
            skin.pedalArt.paintRack(g,r,fx?i+2:i%5,c);
            srvArt::text(g,name,srvArt::rackTitleBounds(r),12,cream);
        }else {
            if(i==srv::vibeDevice)skin.pedalArt.paintVibe(g,pedalCards[size_t(i)],switches[i]&&switches[i]->getToggleState());
            else skin.pedalArt.paintHistorical(g,pedalCards[size_t(i)],i%13,artVariant(i),srv::deviceDescription(i).count,switches[i]&&switches[i]->getToggleState(),name);
        }
        if(dragDevice>=0&&(i==dragDevice||i==dropDevice)){
            g.setColour(i==dropDevice?gold:green);g.drawRoundedRectangle(r.reduced(1.f),4.f,2.f);
            if(i==dropDevice&&i!=dragDevice){
                auto from=std::find(visibleChain.begin(),visibleChain.end(),dragDevice),to=std::find(visibleChain.begin(),visibleChain.end(),i);
                const bool later=from<to;
                auto marker=r;if(rack)marker=later?marker.removeFromBottom(4.f):marker.removeFromTop(4.f);
                else marker=later?marker.removeFromRight(4.f):marker.removeFromLeft(4.f);
                g.fillRoundedRectangle(marker,1.5f);
            }
        }
    }
}

void SRVToneStudioAudioProcessorEditor::layoutStudio(juce::Rectangle<int> body){
    const int cab=roomCab();layoutRoomCab=cab;
    const auto p=srvRoom::layout(body.getWidth(),body.getHeight());const auto origin=body.getPosition();
    const auto at=[&](srvUi::Rect r){return srvCabUi::at(r,origin);};
    roomRect=at(p.scene);roomCaption=at(p.caption);roomSide=at(p.side);
    auto menu=at(p.menu);cabinetMenus[lane][cab].setBounds(menu.removeFromLeft(menu.getWidth()-150).reduced(2));
    modelButtons[3+cab*2].setBounds(menu.removeFromLeft(75).reduced(2));modelButtons[4+cab*2].setBounds(menu.reduced(2));
    (cab?irBLabel:irLabel).setBounds(at(p.ir));
    for(int m=0;m<2;++m){
        roomMicAreas[m]=at(p.micAreas[m]);micButtons[cab][m].setBounds(at(p.micHeaders[m]));
        int n=0;
        for(auto& c:controls)if(c->group==3+cab*2+m){
            auto cell=at(p.cells[m][n++]);c->label.setBounds(cell.removeFromTop(16));
            if(c->choice)c->combo.setBounds(cell.withSizeKeepingCentre(cell.getWidth(),26));
            else c->slider.setBounds(cell);
        }
    }
    int filter=0;
    for(auto& c:controls)if(c->group==7||c->group==8){
        auto cell=at(p.filters[filter++]).reduced(2,0);
        c->label.setBounds(cell.removeFromLeft(104));c->slider.setBounds(cell);
    }
}
void SRVToneStudioAudioProcessorEditor::resized(){
    int w=getWidth(),h=getHeight();
    bank.setBounds(24,57,180,28);preset.setBounds(211,57,juce::jmin(330,w/3),28);
    int x=preset.getRight()+6;favourite.setBounds(x,57,68,28);search.setBounds(x+74,57,110,28);
    save.setBounds(x+190,57,74,28);load.setBounds(x+270,57,68,28);manage.setBounds(x+344,57,78,28);
    compatibility.setBounds(w-191,57,167,28);
    pickup.setBounds(24,88,190,27);evidence.setBounds(222,88,w-514,27);perfStatus.setBounds(w-286,88,262,27);
    ioMeterIn={w-187,22,145,8};ioMeterOut={w-187,36,145,8};
    int cw=(w-48)/srv::laneCount;
    for(int i=0;i<srv::laneCount;++i){
        rigCards[i]={24+i*cw,122,cw-9,151};laneButtons[i].setBounds(rigCards[i].getX()+7,rigCards[i].getY()+5,rigCards[i].getWidth()-14,23);
    }
    const int count=int(tabs.size()),tw=(w-48)/count;
    for(int i=0;i<count;++i)tabs[tabOrder[i]].setBounds(24+i*tw,285,tw-6,30);
    workspace={24,329,w-48,h-368};status.setBounds(24,h-31,w-48,23);
    auto body=workspace.reduced(10);pedalFlowBounds={};
    if(dragRoom)endMicDrag();endRotaryDrag();
    roomRect={};roomCaption={};roomSide={};roomMicAreas.fill(juce::Rectangle<int>{});layoutRoomCab=-1;
    groups.fill(juce::Rectangle<int>{});cabArt.fill(juce::Rectangle<int>{});cabPicture.fill(juce::Rectangle<int>{});sideArt.fill(juce::Rectangle<int>{});artRect={};
    if(page==0){
        auto toolbar=body.removeFromTop(34);
        mixerConsole.setBounds(toolbar.removeFromLeft(108).reduced(2));mixerInput.setBounds(toolbar.removeFromLeft(140).reduced(2));mixerAux.setBounds(toolbar.removeFromLeft(123).reduced(2));mixerRouting.setBounds(toolbar.removeFromLeft(108).reduced(2));mixerFlow.setBounds(toolbar.removeFromLeft(126).reduced(2));
        mixerLevels.setBounds(toolbar.removeFromLeft(152).reduced(2));mixerMidi.setBounds(toolbar.removeFromLeft(85).reduced(2));
        if(mixerView==5){
            auto strip=body.removeFromTop(40);matchLevels.setBounds(strip.removeFromLeft(124).reduced(2));resetLevels.setBounds(strip.removeFromLeft(110).reduced(2));matchInfo.setBounds(strip.reduced(8,2));
            const int cw=body.getWidth()/srv::laneCount;
            for(int l=0;l<srv::laneCount;++l){groups[l]={body.getX()+l*cw,body.getY(),cw-8,body.getHeight()};auto r=groups[l].reduced(12);r.removeFromTop(96);
                const int ch=r.getHeight()/5;for(auto& c:controls)if(c->lane==l){auto cell=r.removeFromTop(ch).reduced(0,4);c->label.setBounds(cell.removeFromTop(20));c->slider.setBounds(cell);}
            }return;
        }
        if(mixerView==6){
            body.removeFromTop(74);
            for(size_t i=0;i<controls.size();++i){
                auto cell=srvPedal::at(srvUi::midiCell(body.getWidth(),body.getHeight(),int(i)),body.getPosition());
                auto& c=*controls[i];c.label.setBounds(cell.removeFromTop(23).withSizeKeepingCentre(170,23));
                c.combo.setBounds(cell.removeFromTop(30).withSizeKeepingCentre(138,28));
            }return;
        }
        if(mixerView==4)return;
        if(mixerView==1){
            modeledLoad.setBounds(body.removeFromTop(44));
            auto grid=body.withSizeKeepingCentre(juce::jmin(880,body.getWidth()),juce::jmin(280,body.getHeight()));int cw=grid.getWidth()/4,ch=grid.getHeight()/2,j=0;
            for(auto& c:controls){auto r=juce::Rectangle<int>(grid.getX()+(j%4)*cw,grid.getY()+(j/4)*ch,cw,ch).reduced(8,8);++j;
                c->label.setBounds(r.removeFromTop(20));if(c->choice)c->combo.setBounds(r.withSizeKeepingCentre(juce::jmin(r.getWidth(),178),28));else c->slider.setBounds(r.withSizeKeepingCentre(96,88));}
            return;
        }
        if(mixerView==2){
            for(int a=0;a<2;++a){
                groups[a]=srvPedal::at(srvUi::auxRack(body.getWidth(),body.getHeight(),a),body.getPosition());
                const auto rack=groups[a];switches[a]->setBounds(srvArt::rackPowerBounds(groups[a]));
                int j=0;for(auto& c:controls)if(c->group==a)
                    layoutEquipmentControl(*c,srvPedal::at(srvUi::photoRackCell(rack.getWidth(),rack.getHeight(),int(srv::AuxCount-1),j++),rack.getPosition()),cream,2);
            }return;
        }
        if(mixerView==3){
            body.removeFromTop(55);const int w=body.getWidth()/srv::laneCount;
            for(int i=0;i<srv::laneCount;++i){
                groups[i]={body.getX()+i*w,body.getY(),w-8,juce::jmin(204,body.getHeight()-34)};
                auto r=groups[i].reduced(12);r.removeFromTop(88);
                if(controls.size()>size_t(i)){auto& c=*controls[i];c.label.setBounds(r.removeFromTop(20));c.combo.setBounds(r.removeFromTop(32));}
            }return;
        }
        {
            const int gap=8,masterW=318,channelCount=legacy()?1:4;
            const int sw=juce::jmin(172,(body.getWidth()-masterW-channelCount*gap)/channelCount);
            auto area=body.withSizeKeepingCentre(sw*channelCount+masterW+gap*channelCount,juce::jmin(body.getHeight()-8,525));
            for(int i=0;i<channelCount;++i)mixerRects[i]={area.getX()+i*(sw+gap),area.getY(),sw,area.getHeight()};
            masterRect={area.getX()+channelCount*(sw+gap),area.getY(),masterW,area.getHeight()};
            const auto geometry=srvUi::mainStrip(masterW,area.getHeight(),!legacy());
            auto at=[&](srvUi::Rect r){return juce::Rectangle<int>(masterRect.getX()+r.x,masterRect.getY()+r.y,r.w,r.h);};
            for(int ch=0;ch<2;++ch)mainMeterRects[ch]=at(geometry.meters[ch]);
            for(auto& c:controls){
                if(c->lane<0){
                    int fader=c->id==srv::mainSpecs[srv::mainLeft].id?0:c->id==srv::mainSpecs[srv::mainRight].id?1:
                       c->id==srv::mainSpecs[legacy()?srv::legacyMainLevel:srv::mainLevel].id?2:-1;
                    if(fader>=0){
                        c->label.setBounds(at(geometry.labels[fader]));c->slider.setSliderStyle(juce::Slider::LinearVertical);
                        c->slider.setTextBoxStyle(juce::Slider::TextBoxBelow,false,58,20);c->slider.setBounds(at(geometry.faders[fader]));
                        if(fader==1)c->slider.setEnabled(proc.getMainBusNumOutputChannels()>1);
                        c->slider.setTooltip(fader==2?"Master gain for both main channels; preserves left/right trims and does not change signal chain stems.":
                            fader==0?"Left main output trim, before shared master gain.":"Right main output trim; stereo main output only.");
                    }else{
                        auto cell=at(geometry.options[c->id==srv::perfSpecs[srv::monoDI].id?0:1]);
                        c->label.setBounds(cell.removeFromTop(19));c->combo.setBounds(cell.reduced(1,3));
                    }
                    continue;
                }
                if(legacy()){
                    auto r=mixerRects[0].reduced(12,8);r.removeFromTop(38);
                    c->label.setBounds(r.removeFromTop(20));c->slider.setSliderStyle(juce::Slider::LinearVertical);
                    c->slider.setTextBoxStyle(juce::Slider::TextBoxBelow,false,64,20);c->slider.setBounds(r.reduced(25,8));continue;
                }
                int i=c->lane;auto r=mixerRects[i].reduced(8,6);r.removeFromTop(34);
                auto buttons=r.removeFromTop(29);const int bw=buttons.getWidth()/3;
                auto pan=r.removeFromTop(62).reduced(2,3);
                auto sends=r.removeFromTop(76);
                auto bottom=r.removeFromBottom(78);
                if(c->toggle){
                    if(c->id==srv::mixId(i,srv::enabled))c->button.setBounds(buttons.removeFromLeft(bw).reduced(1,1));
                    else if(c->id==srv::mixId(i,srv::mute)){buttons.removeFromLeft(bw);c->button.setBounds(buttons.removeFromLeft(bw).reduced(1,1));}
                    else if(c->id==srv::mixId(i,srv::solo))c->button.setBounds(buttons.removeFromRight(bw).reduced(1,1));
                    else c->button.setBounds(bottom.removeFromBottom(25).withSizeKeepingCentre(66,24));
                }else if(c->id==srv::mixId(i,srv::pan)){
                    c->label.setBounds(pan.removeFromTop(18));c->slider.setTextBoxStyle(juce::Slider::TextBoxBelow,false,57,17);c->slider.setBounds(pan);
                }else if(c->id==srv::sendId(i,0)||c->id==srv::sendId(i,1)){
                    auto cell=c->id==srv::sendId(i,0)?sends.removeFromTop(38):sends.removeFromBottom(38);
                    c->label.setBounds(cell.removeFromLeft(53).reduced(1));c->slider.setTextBoxStyle(juce::Slider::TextBoxRight,false,42,18);c->slider.setBounds(cell.reduced(1,3));
                }else if(c->id==srv::mixId(i,srv::alignMs)){
                    bottom.removeFromBottom(26);c->label.setBounds(bottom.removeFromTop(17));c->slider.setBounds(bottom.reduced(0,1));
                }else{
                    c->label.setBounds(r.removeFromTop(19));
                    r.removeFromRight(29);c->slider.setBounds(r.reduced(17,3));
                }
            }
        }return;
    }
    if(modular()||page==4||((page==1||page==6)&&!legacy())){
        pedalCards.fill(juce::Rectangle<int>{});
        auto top=body.removeFromTop(49);
        int slots=(insertDevice.isVisible()?1:0)+(convertPedals.isVisible()?1:0);for(auto& c:controls)if(c->group==-1)++slots;
        const int cellW=juce::jmin(190,top.getWidth()/juce::jmax(1,slots));
        auto cellFor=[&]{return top.removeFromLeft(cellW).reduced(4,2);};
        for(auto& c:controls)if(c->group==-1){
            auto cell=cellFor();c->label.setBounds(cell.removeFromTop(17));
            if(c->choice)c->combo.setBounds(cell.withSizeKeepingCentre(cell.getWidth(),28));else c->slider.setBounds(cell.withSizeKeepingCentre(cell.getWidth(),28));
        }
        if(insertDevice.isVisible()){auto cell=cellFor();insertLabel.setBounds(cell.removeFromTop(17));insertDevice.setBounds(cell.withSizeKeepingCentre(cell.getWidth(),28));}
        if(convertPedals.isVisible()){auto cell=cellFor();convertPedals.setBounds(cell.withSizeKeepingCentre(cell.getWidth(),28));}
        auto hint=body.removeFromTop(23).reduced(4,0);
        if(page==1&&modular()&&visibleChain.size()>srvPedal::pageCapacity){
            chainPagePrev.setVisible(true);chainPageNext.setVisible(true);
            chainPagePrev.setEnabled(chainPage>0);chainPageNext.setEnabled((chainPage+1)*srvPedal::pageCapacity<int(visibleChain.size()));
            chainPageNext.setBounds(hint.removeFromRight(76));chainPagePrev.setBounds(hint.removeFromRight(76));
            chainHint.setText("Follow numbered cables | Page "+juce::String(chainPage+1)+" of "+juce::String((int(visibleChain.size())+srvPedal::pageCapacity-1)/srvPedal::pageCapacity)+" | Standby retains pedals",juce::dontSendNotification);
        }else if(page==1&&modular()){
            chainHint.setText("Follow numbered cables from input to output. Drag to reorder; standby retains pedals.",juce::dontSendNotification);
        }
        chainHint.setBounds(hint);
        if(page==4||(page==6&&modular())){layoutRack(body,page==4);return;}
        if(modular()){
            const int first=chainPage*srvPedal::pageCapacity,count=std::min(srvPedal::pageCapacity,int(visibleChain.size())-first);if(count<=0)return;
            for(int k=0;k<int(visibleChain.size());++k){int i=visibleChain[k];bool shown=k>=first&&k<first+count;
                movePrev[i].setVisible(shown);moveNext[i].setVisible(shown);removeDevice[i].setVisible(shown);if(switches[i])switches[i]->setVisible(shown);
                for(auto& c:controls)if(c->group==i){c->label.setVisible(shown);c->slider.setVisible(shown&&!c->choice);c->combo.setVisible(shown&&c->choice&&!c->toggle);c->button.setVisible(shown&&c->toggle);}
            }
            std::array<int,12> devices{},variants{};for(int n=0;n<count;++n){devices[n]=visibleChain[size_t(first+n)];if(devices[n]!=srv::vibeDevice)variants[n]=artVariant(devices[n]);}
            pedalFlowBounds=body;
            auto layout=srvPedal::historicalBoard(body.getWidth(),body.getHeight(),devices,count,srv::vibeDevice,variants);
            auto origin=body.getPosition();
            for(int n=0;n<count;++n){
                const int i=devices[n];auto slot=layout[n];
                auto action=srvPedal::at(slot,origin).removeFromTop(25).withSizeKeepingCentre(112,24);
                placeChainActions(i,action,false);
                auto shell=slot;shell.y+=25;shell.h-=25;
                pedalCards[size_t(i)]=srvPedal::at(shell,origin);
                if(i==srv::vibeDevice){
                    auto geo=srvPedal::vibeCard(shell.w,shell.h);auto p=pedalCards[size_t(i)].getPosition();
                    if(switches[i]){switches[i]->setBounds(srvPedal::at(geo.power,p));switches[i]->photoArt=&skin.pedalArt;switches[i]->family=5;switches[i]->photoInk=cream;}
                    int j=0;for(auto& c:controls)if(c->group==i){
                        const bool treadle=j==3;
                        layoutEquipmentControl(*c,srvPedal::at(geo.cells[j++],p),cream,2,treadle,treadle);
                        if(treadle)c->slider.setTooltip("Drag the speed treadle vertically");
                    }
                    continue;
                }
                const auto geo=srvPedal::historicalCard(shell.w,shell.h,i%13,artVariant(i),srv::deviceDescription(i).count);
                const auto p=pedalCards[size_t(i)].getPosition();
                const int family=i%13;const auto ink=srvPedal::historicalInk(family,artVariant(i));
                if(switches[i]){
                    switches[i]->setBounds(srvPedal::at(geo.power,p));
                    switches[i]->photoPad=srvPedal::hasPad(family)||family==2;
                    switches[i]->photoInk=family==6||family==7?juce::Colour(0xff171f19):family==9?cream:ink;
                }
                int j=0;for(auto& c:controls)if(c->group==i){
                    const bool treadle=family==2&&j==0;
                    layoutEquipmentControl(*c,srvPedal::at(geo.cells[j++],p),ink,srvPedal::style(family).knob,treadle);
                    if(treadle)c->slider.setTooltip("Drag the wah treadle vertically (manual mode)");
                }
            }
            return;
        }
    }
    if(page==3){
        auto top=body.removeFromTop(42);cabBackgroundMenu.setBounds(srvPedal::at(srvUi::appearanceSelector(top.getWidth()),top.getPosition()));top.removeFromRight(188);top.removeFromLeft(230);for(auto& c:controls)if(c->group==2){bool power=c->id==srv::mixId(lane,srv::enabled);c->label.setBounds(top.removeFromLeft(power?86:95));c->combo.setBounds(top.removeFromLeft(power?100:205).reduced(2,7));}
        auto nav=body.removeFromTop(32);
        studioViewButton.setBounds(nav.removeFromLeft(100).reduced(2));precisionViewButton.setBounds(nav.removeFromLeft(100).reduced(2));
        studioViewButton.setToggleState(roomView,juce::dontSendNotification);precisionViewButton.setToggleState(!roomView,juce::dontSendNotification);
        const int active=roomCab();
        for(int c=0;c<2;++c){
            roomCabButtons[c].setVisible(roomView);
            roomCabButtons[c].setBounds(nav.removeFromLeft(110).reduced(2));
            roomCabButtons[c].setToggleState(c==active,juce::dontSendNotification);
            roomCabButtons[c].setEnabled(srvCabUi::enabled(cv(srv::cabMode)>.5f,c));
            const bool show=!roomView||c==active;
            cabinetMenus[lane][c].setVisible(show);modelButtons[3+c*2].setVisible(show);modelButtons[4+c*2].setVisible(show);
            (c?irBLabel:irLabel).setVisible(show);
            for(auto& b:micButtons[c])b.setVisible(show);
        }
        roomGuidesButton.setVisible(roomView);roomGuidesButton.setBounds(nav.removeFromLeft(100).reduced(2));
        for(auto& c:controls)if(c->group>=3&&c->group<=6){
            const bool show=!roomView||(c->group-3)/2==active;
            c->label.setVisible(show);if(c->choice)c->combo.setVisible(show);else c->slider.setVisible(show);
        }
        if(roomView){layoutStudio(body);return;}
        int w=body.getWidth()/2;
        for(int i=0;i<2;++i){
            groups[i]={body.getX()+i*w,body.getY(),w-7,body.getHeight()};auto r=groups[i].reduced(10);r.removeFromTop(26);
            auto row=r.removeFromTop(32);cabinetMenus[lane][i].setBounds(row.removeFromLeft(row.getWidth()-150).reduced(2));modelButtons[3+i*2].setBounds(row.removeFromLeft(75).reduced(2));modelButtons[4+i*2].setBounds(row.reduced(2));
            (i?irBLabel:irLabel).setBounds(r.removeFromTop(23));
            auto art=r.removeFromTop(juce::jlimit(105,220,r.getHeight()-2*81-34-23)).reduced(2,2);
            const auto geometry=srvCabUi::layout(art.getWidth(),art.getHeight());const auto origin=art.getPosition();
            cabPicture[i]=srvCabUi::at(geometry.cabinet,origin);cabArt[i]=srvCabUi::at(geometry.front,origin);sideArt[i]=srvCabUi::at(geometry.distance,origin);
            auto select=r.removeFromTop(23);
            for(int m=0;m<2;++m){
                const int half=cabPicture[i].getWidth()/2;
                micButtons[i][m].setBounds(juce::Rectangle<int>(cabPicture[i].getX()+m*half,select.getY(),half,select.getHeight()).reduced(1,1));
            }
            auto bottom=r.removeFromBottom(34);
            for(int m=0;m<2;++m){
                auto line=r.removeFromTop(r.getHeight()/(2-m));const int cw=line.getWidth()/6;int j=0;
                for(auto& c:controls)if(c->group==i*2+m+3){auto cell=juce::Rectangle<int>(line.getX()+j++*cw,line.getY(),cw,line.getHeight()).reduced(2,1);
                    c->label.setBounds(cell.removeFromTop(16));if(c->choice)c->combo.setBounds(cell.withSizeKeepingCentre(cell.getWidth(),26));else c->slider.setBounds(cell);}
            }
            int count=i?1:2;
            for(auto& c:controls)if(c->group==7+i){auto cell=bottom.removeFromLeft((groups[i].getWidth()-20)/count).reduced(2,0);c->label.setBounds(cell.removeFromLeft(104));c->slider.setBounds(cell);}
        }return;
    }
    if(page==1||page==4||page==6){
        if(page==6){
            // Original global board retained for factory-preset compatibility;
            // present the same settings as four rack modules.
            const int mask=activeLegacyGlobal();int rows=0;for(int i=0;i<4;++i)if(mask&(1<<i))++rows;
            const int rh=juce::jmin(112,body.getHeight()/juce::jmax(1,rows));int row=0;
            for(int i=0;i<4;++i)if(mask&(1<<i)){
                groups[i]={body.getX()+3,body.getY()+row++*rh+2,body.getWidth()-6,rh-5};
                const auto rack=groups[i];const auto p=rack.getPosition();
                removeDevice[i].setBounds(srvPedal::at(srvUi::photoRackActions(rack.getHeight()),p).removeFromLeft(64).reduced(1,1));
                if(switches[i])switches[i]->setBounds(srvArt::rackPowerBounds(groups[i]));
                std::vector<Control*> active;for(auto& c:controls)if(c->group==i)active.push_back(c.get());
                for(int j=0;j<int(active.size());++j)
                    layoutEquipmentControl(*active[j],srvPedal::at(srvUi::photoRackCell(rack.getWidth(),rack.getHeight(),int(active.size()),j),p),cream,2);
            }return;
        }
        const int gw=body.getWidth()/4,drive=int(tone(lane,srv::pedal));
        for(int g=0;g<4;++g){
            auto slot=juce::Rectangle<int>(body.getX()+g*gw,body.getY(),gw-8,body.getHeight());
            groups[g]=slot.withSizeKeepingCentre(juce::jmin(209,slot.getWidth()),juce::jmin(300,slot.getHeight()));
            std::vector<Control*> active;for(auto& c:controls)if(c->group==g)active.push_back(c.get());
            const int count=int(active.size()),device=srvPedal::legacyFamily(g,drive);
            const auto geo=srvPedal::card(groups[g].getWidth(),groups[g].getHeight(),device,count,false);
            for(int j=0;j<count;++j){
                layoutEquipmentControl(*active[size_t(j)],srvPedal::at(geo.cells[j],groups[g].getPosition()),srvPedal::ink(device),srvPedal::style(device).knob);
            }
        }return;
    }
    if(page==2){
        auto row=body.removeFromTop(36);
        ampMenus[lane].setBounds(row.removeFromLeft(juce::jmin(290,row.getWidth()/3)).reduced(3));
        for(int i=0;i<3;++i)modelButtons[i].setBounds(row.removeFromLeft(98).reduced(3));
        ampBackgroundMenu.setBounds(srvPedal::at(srvUi::appearanceSelector(body.getWidth()),juce::Point<int>(body.getX(),row.getY())));row.removeFromRight(188);namLabel.setBounds(row.reduced(3));
        int optionsCount=0,knobCount=0,switchCount=0;
        for(auto& c:controls){if(c->group==0)++knobCount;else if(c->group==2)++switchCount;else ++optionsCount;}
        // All software-only choices and continuous trims sit above the image.
        auto options=body.removeFromTop(54);int index=0;
        for(auto& c:controls)if(c->group==1||c->group==3){
            auto slot=srvAmp::at(srvAmp::cell({0,0,options.getWidth(),options.getHeight()},optionsCount,index++,185),options.getPosition()).reduced(5,2);
            c->label.setBounds(slot.removeFromTop(18));
            if(c->choice)c->combo.setBounds(slot.withSizeKeepingCentre(slot.getWidth(),28));
            else {c->slider.setTextBoxStyle(juce::Slider::TextBoxRight,false,48,18);c->slider.setBounds(slot.withSizeKeepingCentre(slot.getWidth(),28));}
        }
        body.removeFromTop(5);
        ampScene=body; ampOrigin=body.getPosition();ampGeometry=srvAmp::geometry(body.getWidth(),body.getHeight(),lastAmpUi>=0?lastAmpUi:ampUiModel(),switchCount,knobCount);
        ampOrigin.y+=srvRoom::ampFloorOffset(body.getHeight(),ampGeometry.outer.y,ampGeometry.outer.h,(lastAmpUi>=0?lastAmpUi:ampUiModel())==srvAmp::Nam);
        artRect=srvAmp::at(ampGeometry.outer,ampOrigin);ampPowerArea=srvAmp::at(ampGeometry.power,ampOrigin);
        // Resample the photograph and render the hardware plate only on layout
        // changes, not at each meter/timer repaint or audio block.
        const int displayModel=lastAmpUi>=0?lastAmpUi:ampUiModel();
        ampBackdrop=juce::Image(juce::Image::ARGB,artRect.getWidth(),artRect.getHeight(),true);
        {
            juce::Graphics picture(ampBackdrop);
            srvAmp::paintBase(picture,ampImage,srvAmp::photo(displayModel),ampGeometry,
                {-ampGeometry.outer.x,-ampGeometry.outer.y},displayModel);
        }
        int k=0,j=0;
        for(auto& c:controls){
            if(c->group==0){
                const int index=k++;
                const auto geo=srvAmp::knobGeometry(ampGeometry,displayModel,knobCount,index);
                c->label.setBounds(srvAmp::at(geo.label,ampOrigin));
                c->label.setFont(juce::Font(juce::FontOptions(10.f)));
                c->slider.setTextBoxStyle(geo.inlineValue?juce::Slider::TextBoxRight:juce::Slider::TextBoxBelow,false,juce::jmin(geo.valueW,geo.slider.w),geo.valueH);
                c->slider.setBounds(srvAmp::at(geo.slider,ampOrigin));
                c->slider.setColour(juce::Slider::textBoxBackgroundColourId,srvAmp::metal(srvAmp::photo(displayModel).plate).withAlpha(.23f));
                c->slider.setColour(juce::Slider::textBoxTextColourId,srvAmp::ink(srvAmp::photo(displayModel).plate));
                c->slider.setColour(juce::Slider::textBoxOutlineColourId,juce::Colours::transparentBlack);
                if(displayModel==srvAmp::Nam)c->slider.setTextValueSuffix(juce::String());
            }else if(c->group==2){
                auto slot=srvAmp::at(srvAmp::switchCell(ampGeometry.switches,switchCount,j++),ampOrigin).reduced(2,0);
                c->label.setFont(juce::Font(juce::FontOptions(10.f)));
                c->label.setBounds(slot.removeFromTop(10));
                if(c->toggle){c->button.getProperties().set("srvAmpInk",juce::var(int(srvAmp::ink(srvAmp::photo(displayModel).plate).getARGB())));c->button.setBounds(slot.withSizeKeepingCentre(slot.getWidth(),juce::jmin(22,slot.getHeight())));}
                else c->combo.setBounds(slot.withSizeKeepingCentre(slot.getWidth(),juce::jmin(20,slot.getHeight())));
            }
        }
        return;
    }
    artRect=body.removeFromLeft(body.getWidth()*37/100).reduced(14);body.removeFromLeft(14);
    if(page==5){
        if(switches[3])switches[3]->setBounds(artRect.removeFromBottom(42));
        rotaryTitle=artRect.removeFromTop(28);
        rotaryGuidesButton.setBounds(rotaryTitle.removeFromRight(76).reduced(2));
        rotaryCaption=artRect.removeFromBottom(48);
        rotaryDualLayout=!legacy()&&rotaryModel()==2;
        if(rotaryDualLayout)rotaryArt.loadGemini();
        rotaryPicture=rotaryArt.pictureBounds(artRect.reduced(0,4),rotaryDualLayout);
    }
    auto r=body.reduced(8);r.removeFromTop(20);int cols=page==5?4:3,rows=(int(controls.size())+cols-1)/cols;
    int cellW=r.getWidth()/cols,cellH=r.getHeight()/juce::jmax(1,rows);
    for(size_t i=0;i<controls.size();++i){auto cell=juce::Rectangle<int>(r.getX()+int(i%cols)*cellW,r.getY()+int(i/cols)*cellH,cellW,cellH).reduced(5,4);auto& c=*controls[i];c.label.setBounds(cell.removeFromTop(18));if(c.choice)c.combo.setBounds(cell.withSizeKeepingCentre(cell.getWidth(),30));else c.slider.setBounds(cell);}
}
void SRVToneStudioAudioProcessorEditor::paintRig(juce::Graphics& g){
    for(int i=0;i<srv::laneCount;++i){
        auto r=rigCards[i].toFloat();bool on=legacy()?i==0:mx(i,srv::enabled)>.5f;
        srvArt::chassis(g,r,i==lane?juce::Colour(0xff3f4b42):panel,6);
        auto art=r.reduced(8);art.removeFromTop(26);
        int a=juce::roundToInt(tone(i,srv::ampModel)),c=laneCabinetModel(i,0),p=juce::roundToInt(tone(i,srv::pedal));
        if(!legacy()&&proc.value(srv::boardId(i,srv::modularBoard))>.5f){
            srv::BoardValues b{};for(size_t j=0;j<srv::BoardCount;++j)b[j]=proc.value(srv::boardId(i,j));
            p=0;for(int device:srv::completePedalOrder(b))if(device>=2&&srv::pedalEnabled(b,device)){auto d=srv::devices[size_t(device%13)];p=d.on==srv::ts808On?1:(d.on==srv::ts9On||d.on==srv::ts10On)?2:d.on==srv::geOn?3:d.on==srv::siOn?4:5;break;}
        }
        const bool nam=proc.value(srv::fxId(i,srv::namOn))>.5f&&proc.localReady(i,true);
        const int summaryModel=srvAmp::uiModel(a,nam,sssSelected(i),bbSelected(i),vintageSelected(i));
        auto head=art.removeFromTop(42);
        lanePanels.paint(g,head.toNearestInt(),summaryModel,on);
        auto row=art.removeFromTop(38);srvArt::pedal(g,row.removeFromLeft(32).reduced(2),p,on&&p>0);
        if(!legacy()&&mx(i,srv::rotaryRoute)>0){auto spin=row.removeFromRight(36);srvArt::rotary(g,spin.reduced(2),rotorAngle[i],on&&proc.value(srv::fxId(i,srv::rotaryOn))>.5f,false);}
        const bool full=nam&&proc.value(srv::fxId(i,srv::namCab))>.5f;
        const bool dual=proc.value(srv::cabId(i,srv::cabMode))>.5f;
        const bool irA=proc.value(srv::fxId(i,srv::irOn))>.5f,irB=proc.value(srv::cabId(i,srv::secondIR))>.5f;
        auto cabinet=row.reduced(3,2);
        auto drawCab=[&](juce::Rectangle<float> r,int model,bool ir,int slot){
            if(ir){srvArt::chassis(g,r,back,3);srvArt::text(g,proc.localReady(i,false,slot)?(slot?"IR B":"IR A"):"IR missing",r,10,proc.localReady(i,false,slot)?cream:gold);}
            else if(model==14)studioRoom.paintCabinet(g,r.toNearestInt(),model);else srvArt::cab(g,r,model);
        };
        if(full){srvArt::chassis(g,cabinet,back,3);srvArt::text(g,"NAM full rig",cabinet,10,muted);}
        else if(dual){auto aRect=cabinet.removeFromLeft(cabinet.getWidth()*.5f);drawCab(aRect.reduced(1),c,irA,0);drawCab(cabinet.reduced(1),laneCabinetModel(i,1),irB,1);}
        else drawCab(cabinet,c,irA,0);
        auto name=nam?juce::String("NAM capture"):juce::String(vintageSelected(i)>0?srv::vintage::name(vintageSelected(i)):sssSelected(i)?"SSS #002":bbSelected(i)?"Bluesbreaker 1962":srvArt::ampName(a));
        if(!full){if(dual)name+=" - Dual cab";else if(irA)name+=" + IR";}
        srvArt::text(g,name,art.removeFromTop(15),10,on?cream:muted);
        horizontalMeter(g,art.removeFromTop(6).toNearestInt(),meter[i]);
        if(!on){g.setColour(juce::Colours::black.withAlpha(.32f));g.fillRoundedRectangle(r.withTrimmedTop(76),6);}
    }
}
void SRVToneStudioAudioProcessorEditor::paintStudio(juce::Graphics& g){
    const int cab=roomCab(),model=cabinetModel(cab);
    const bool native=nativeCabActive(cab);
    const bool preview=srvCabUi::cabinetPreview(cv(srv::cabMode)>.5f,cab,fullRig(),irSelected(cab),proc.localReady(lane,false,cab),model);
    juce::String notice;
    if(!native)notice=fullRig()?"Full rig NAM - select Amp only to use native cabinets":irSelected(cab)?
        (proc.localReady(lane,false,cab)?"Loaded IR - captured microphone position is fixed":"IR missing - native cabinet fallback"):"Cabinet bypassed";
    else if(!srvRoom::cabinet(model).photo)notice="Illustrated cabinet where studio imagery is unavailable";
    srvArt::chassis(g,roomSide.toFloat(),juce::Colour(0xff343b38),6.f);
    for(auto r:roomMicAreas)srvArt::chassis(g,r.toFloat(),juce::Colour(0xff252a29),5.f);
    studioRoom.paint(g,roomRect,model,preview,native,roomPoses(cab),micFocus[cab],roomGuidesButton.getToggleState(),notice);
    if(native)srvArt::text(g,"Drag mic: X / Y   |   Drag stand base: depth   |   Scroll: depth",roomCaption.toFloat(),12.f,muted);
}
void SRVToneStudioAudioProcessorEditor::paintWorkspace(juce::Graphics& g){
    srvArt::chassis(g,workspace.toFloat(),panel,7);
    if(page==0){
        if(mixerView==5){
            auto db=[](float x){return x<.000001f?juce::String("-inf"):juce::String(20.f*std::log10(x),1);};
            for(int l=0;l<srv::laneCount;++l){auto r=groups[l].toFloat();srvArt::chassis(g,r,juce::Colour(0xff333b39),6);r=r.reduced(10);
                srvArt::text(g,juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+l)),r.removeFromTop(25),16,gold);
                srvArt::text(g,"DI split: "+db(splitDisplay[l])+" dBFS",r.removeFromTop(23),13,cream);
                srvArt::text(g,"Before trim: "+db(preTrimDisplay[l])+" dBFS",r.removeFromTop(23),13,muted);
                srvArt::text(g,mx(l,srv::enabled)>.5f?"Fixed trim / internal returns":"Chain off",r.removeFromTop(18),11,muted);
            }return;
        }
        if(mixerView==6){
            auto r=workspace.reduced(18).withTrimmedTop(40);
            srvArt::text(g,"MIDI expression / wah",r.removeFromTop(26).toFloat(),18,gold);
            srvArt::text(g,"Choose channel and CC (usually 11 or 4). Enable the wah in Manual mode; Off disables MIDI.",r.removeFromTop(24).toFloat(),13,cream);
            srvArt::text(g,"Standalone: enable MIDI input in Audio Settings. VST3: route MIDI CC from your DAW.",r.removeFromTop(24).toFloat(),12,muted);
            for(size_t i=1;i<controls.size();++i){auto b=controls[i]->combo.getBounds().translated(0,34);srvArt::text(g,"Live treadle: "+juce::String(proc.midiWahPositions[i-1].load(),0)+" %",b.toFloat(),13,muted);}
            return;
        }
        if(mixerView==4){
#if defined(SRV_NATIVE_APP)
            constexpr bool standalone=true;
#else
            constexpr bool standalone=false;
#endif
            srvFlow::paint(g,workspace.reduced(10).withTrimmedTop(34),standalone,legacy());
            return;
        }
        if(mixerView==1){
            auto r=workspace.reduced(18).toFloat();r.removeFromTop(94);
            srvArt::text(g,"Pickup and cable loading",r.removeFromTop(30),17,cream);
            srvArt::text(g,"Manual or estimated first-device impedance. Existing interface loading cannot be undone.",r.removeFromBottom(30),13,muted);
            return;
        }
        if(mixerView==2){
            for(int a=0;a<2;++a){auto r=groups[a].toFloat();skin.pedalArt.paintRack(g,r,a?4:1,a?juce::Colour(0xff4a526a):juce::Colour(0xff4c665f));
                srvArt::text(g,a?"AUX B REVERB":"AUX A REVERB",srvArt::rackTitleBounds(r),12,cream);}
            srvArt::text(g,"Wet returns feed the main mix only. Sends are post-fader and pan.",workspace.toFloat().reduced(18).removeFromBottom(35),13,muted);return;
        }
        if(mixerView==3){
            auto r=workspace.reduced(10).withTrimmedTop(34);
            #if defined(SRV_NATIVE_APP)
            srvArt::text(g,"Standalone: all active signal chains feed the main monitor mix.",r.removeFromTop(40).toFloat(),14,muted);
#else
            srvArt::text(g,legacy()?"Original session processes Signal Chain A only.":"Main stereo: 1/2. Signal chain stems are post-fader, pan and effects.",r.removeFromTop(40).toFloat(),14,muted);
#endif
            for(int i=0;i<srv::laneCount;++i){auto card=groups[i].toFloat();srvArt::chassis(g,card,juce::Colour(0xff343b38),6);card=card.reduced(10);
            srvArt::text(g,juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+i)),card.removeFromTop(34),20,gold);
            #if defined(SRV_NATIVE_APP)
            srvArt::text(g,"Main monitor",card.removeFromTop(25),15);
#else
            srvArt::text(g,"Host pair "+juce::String(3+i*2)+"/"+juce::String(4+i*2),card.removeFromTop(25),15);
#endif
            #if defined(SRV_NATIVE_APP)
            srvArt::text(g,"DAW stem routing retained",card.removeFromTop(25),12,muted);
#else
            srvArt::text(g,proc.stemAvailable(i)?"Bus active":"Bus disabled (main fallback)",card.removeFromTop(25),12,proc.stemAvailable(i)?green:gold);
#endif
            horizontalMeter(g,card.removeFromBottom(10).toNearestInt(),meter[i]);}
            auto bottom=workspace.reduced(22).removeFromBottom(34);
#if defined(SRV_NATIVE_APP)
            srvArt::text(g,"Hardware input and output are selected in Audio Settings. Saved VST3 routing is not changed.",bottom.toFloat(),13,muted);
#else
            srvArt::text(g,"Enable the named stereo outputs in the DAW. Pair numbers assume all buses are enabled.",bottom.toFloat(),13,muted);
#endif
            return;
        }
        auto meterStrip=[&](juce::Rectangle<float> r,float v){
            g.setColour(juce::Colour(0xff0c1010));g.fillRoundedRectangle(r,2.f);
            const float db=20.f*std::log10(std::max(v,1.e-5f)),amount=juce::jlimit(0.f,1.f,(db+48.f)/48.f);
            auto fill=r.withTrimmedTop(r.getHeight()*(1.f-amount));
            g.setGradientFill(juce::ColourGradient(gold,r.getX(),r.getY(),green,r.getX(),r.getBottom(),false));g.fillRoundedRectangle(fill,2.f);
            g.setColour(juce::Colour(0xff161b1a));for(float y=r.getY()+5.f;y<r.getBottom();y+=6.f)g.drawHorizontalLine(int(y),r.getX(),r.getRight());
        };
        for(int i=0;i<(legacy()?1:srv::laneCount);++i){
            auto r=mixerRects[i].toFloat();srvArt::mixerStrip(g,r,i==lane);
            srvArt::text(g,juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+i)),r.removeFromTop(30.f),13,gold);
            if(legacy())continue;
            auto m=mixerRects[i].toFloat().reduced(9.f);m.removeFromTop(226.f);m.removeFromBottom(95.f);meterStrip(m.removeFromRight(13.f),meter[i]);
        }
        srvArt::mixerStrip(g,masterRect.toFloat(),false);
        srvArt::text(g,"MAIN STEREO",masterRect.toFloat().removeFromTop(30.f),13,gold);
        for(int ch=0;ch<2;++ch)meterStrip(mainMeterRects[ch].toFloat(),ch==1&&proc.getMainBusNumOutputChannels()<2?0.f:mainMeters[ch]);
        return;
    }
    if(modular()||page==4){paintChain(g,page==6||page==4);return;}
    if(page==1||page==6||page==4){
        const bool fx=page==4;int drive=juce::roundToInt(page==6?proc.value(srv::frontId(srv::pedal)):tone(lane,srv::pedal));
        const std::array<juce::Colour,4> colors=fx?std::array<juce::Colour,4>{juce::Colour(0xff3d5558),juce::Colour(0xff72503b),juce::Colour(0xff4a5466),juce::Colour(0xff444640)}:
            std::array<juce::Colour,4>{juce::Colour(0xff4a5252),juce::Colour(0xff303434),srvArt::pedalColor(drive),juce::Colour(0xff79613f)};
        const std::array<juce::String,4> title=fx?std::array<juce::String,4>{"TREMOLO","ANALOG DELAY","REVERB","OUTPUT / ROTARY"}:
            std::array<juce::String,4>{"INPUT / COMP", "WAH",drive==0&&page==1?juce::String("DRIVE PEDAL"):choiceName(srv::specs[srv::pedal],float(drive)),"OCTAVE / BOOST"};
        for(int i=0;i<4;++i){
            auto r=groups[i].toFloat();if(r.isEmpty())continue;
            if(page==6){skin.pedalArt.paintRack(g,r,i,colors[i]);srvArt::text(g,title[i],srvArt::rackTitleBounds(r),12);continue;}
            const int family=srvPedal::legacyFamily(i,drive);
            int count=0;for(const auto& c:controls)if(c->group==i)++count;
            skin.pedalArt.paintCase(g,groups[i],family,count,false,false,title[i]);
        }
        if(page==1)srvArt::text(g,"Fixed order: Input / comp / gate > Wah > Octave > Drive > Boost > Amplifier",workspace.reduced(16).removeFromBottom(25).toFloat(),12,muted);
        return;
    }
    if(page==2){
        const int model=lastAmpUi>=0?lastAmpUi:ampUiModel();const auto& photo=srvAmp::photo(model);
        const bool on=legacy()?lane==0:mx(lane,srv::enabled)>.5f;
        if(ampBackgroundMenu.getSelectedId()>1){juce::Graphics::ScopedSaveState state(g);g.reduceClipRegion(ampScene);g.setOpacity(1.f);srvRoom::paintRegisteredBackground(g,backgrounds[ampBackgroundMenu.getSelectedId()-1],ampScene.toFloat(),ampBackgroundMenu.getSelectedId()-1,srvRoom::ampFloorSeam);}
        if(ampBackgroundMenu.getSelectedId()>1&&model!=srvAmp::Nam)srvRoom::shadow(g,float(artRect.getCentreX()),float(artRect.getBottom()-2),artRect.getWidth()*.50f,10.f,.55f);
        if(ampBackdrop.isValid()){juce::Graphics::ScopedSaveState state(g);g.setOpacity(1.f);g.drawImageAt(ampBackdrop,artRect.getX(),artRect.getY());}
        else srvAmp::paintBase(g,ampImage,photo,ampGeometry,ampOrigin,model);
        srvAmp::paintPower(g,photo,ampGeometry,ampOrigin,on);
        if(model==srvAmp::Nam){
            auto r=artRect.withY(artRect.getBottom()+7).withHeight(24).toFloat();
            srvArt::text(g,proc.localReady(lane,true)?"Post-capture volume and EQ (dB)":"Capture unavailable - native fallback",r,13.f,muted);
        }
        return;
    }
    if(page==3){
        auto title=juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+lane))+" - Cabinet / Mic";
        srvArt::text(g,title,workspace.reduced(10).removeFromTop(42).removeFromLeft(230).toFloat(),17,gold);
        if(roomView){paintStudio(g);return;}
        for(int i=0;i<2;++i){
            auto r=groups[i].toFloat();srvArt::chassis(g,r,juce::Colour(0xff343b38),6);
            const bool dual=cv(srv::cabMode)>.5f;const bool enabled=srvCabUi::enabled(dual,i);const bool native=nativeCabActive(i);
            srvArt::text(g,i?"Cabinet B / Right":"Cabinet A / Left or both",r.removeFromTop(27),16,enabled?gold:muted);
            const int cab=cabinetModel(i);
            if(cabBackgroundMenu.getSelectedId()>1){juce::Graphics::ScopedSaveState state(g);g.setOpacity(1.f);srvRoom::paintRegisteredBackground(g,backgrounds[juce::jlimit(0,8,cabBackgroundMenu.getSelectedId()-1)],cabPicture[i].toFloat(),cabBackgroundMenu.getSelectedId()-1,.69f);}
            if(srvCabUi::cabinetPreview(dual,i,fullRig(),irSelected(i),proc.localReady(lane,false,i),cab))
                studioRoom.paintCabinet(g,cabPicture[i],cab);
            auto front=cabArt[i].toFloat(),side=sideArt[i].toFloat();
            srvArt::chassis(g,front,back,4);srvArt::chassis(g,side,back,4);
            srvArt::text(g,"Speaker / X-Y",front.removeFromTop(18.f),12,muted);
            srvArt::text(g,"Distance: 2-100 cm",side.removeFromTop(18.f),12,muted);
            if(!native){
                const char* why=!enabled?"Enable dual cabinet stereo":fullRig()?"Full rig NAM: choose Amp only above":irSelected(i)?(proc.localReady(lane,false,i)?"Captured mic position is fixed":"IR missing; native fallback"):"Cabinet bypassed";
                auto over=front.getUnion(side);g.setColour(juce::Colours::black.withAlpha(.45f));g.fillRoundedRectangle(over,4.f);srvArt::text(g,why,over.reduced(6.f),13,cream);
            }else{
                auto area=micFrontArea(i);srvArt::speaker(g,area.getCentreX(),area.getCentreY(),area.getWidth()*.5f);
                g.setColour(muted.withAlpha(.35f));g.drawLine(area.getX(),area.getCentreY(),area.getRight(),area.getCentreY(),1.f);g.drawLine(area.getCentreX(),area.getY(),area.getCentreX(),area.getBottom(),1.f);
                auto depth=micSideArea(i);
                g.setColour(muted);g.drawLine(depth.getX(),depth.getY(),depth.getX(),depth.getBottom(),2.f);
                for(int step=0;step<=4;++step){float x=depth.getX()+depth.getWidth()*step*.25f;g.setColour(line);g.drawLine(x,depth.getY(),x,depth.getBottom(),1.f);}
                for(int pass=0;pass<2;++pass){
                    int m=pass?micFocus[i]:1-micFocus[i];auto axes=srv::micAxes[i][m];
                    const auto point=micPoint(i,m);const auto accent=m==micFocus[i]?gold:green;
                    auto marker=juce::Rectangle<float>(point.x-9.f,point.y-9.f,18.f,18.f);
                    g.setColour(back);g.fillEllipse(marker);g.setColour(accent);g.drawEllipse(marker,2.f);srvArt::text(g,juce::String(m+1),marker,12,accent);
                    const float x=depth.getX()+depth.getWidth()*(cv(axes.distance)-2.f)/98.f;
                    const float y=depth.getY()+depth.getHeight()*(m?.74f:.26f);
                    g.setColour(accent.withAlpha(.8f));g.drawLine(depth.getX(),y,x,y,1.4f);
                    auto handle=juce::Rectangle<float>(x-8.f,y-9.f,16.f,18.f);g.setColour(back);g.fillRoundedRectangle(handle,3.f);g.setColour(accent);g.drawRoundedRectangle(handle,3.f,1.7f);srvArt::text(g,juce::String(m+1),handle,11,accent);
                }
            }
            auto caption=cabArt[i].getUnion(sideArt[i]).toFloat().withY(float(cabArt[i].getBottom()+2)).withHeight(21.f);
            if(native)srvArt::text(g,"Drag front or side to position mic",caption,12,muted);
        }return;
    }
    if(page==5){
        const int model=rotaryModel();const bool dual=!legacy()&&model==2;
        const bool active=!fullRig()&&proc.value(srv::fxId(lane,srv::rotaryOn))>.5f&&(legacy()||mx(lane,srv::rotaryRoute)>0)&&
                          (legacy()||mx(lane,srv::enabled)>.5f);
        const float hz=proc.rotorRates[lane].load(),hornHz=proc.hornRates[lane].load();
        srvArt::text(g,legacy()?"Original modulation":dual?"DUAL ROTOR":model==1?"VIBRATONE":"ORIGINAL ROTARY",rotaryTitle.toFloat(),14,gold);
        rotaryArt.paint(g,rotaryPicture,dual,rotaryGuidesButton.getToggleState(),active&&!legacy(),rotaryMicSupported(),
                        rotaryDisplay[lane].drum,rotaryDisplay[lane].horn,{{rotaryMicPose(0),rotaryMicPose(1)}},rotaryMicCount());
        auto caption=rotaryCaption.toFloat();
        auto line=caption.removeFromTop(24.f);
        if(fullRig())srvArt::text(g,"Full-rig NAM: rotary bypassed",line,13,muted);
        else if(!active)srvArt::text(g,"Bypassed",line,13,muted);
        else if(legacy())srvArt::text(g,"Original modulation",line,13,muted);
        else if(dual){
            srvArt::text(g,"Horn "+juce::String(hornHz*60,0)+" RPM",line.removeFromLeft(line.getWidth()*.5f),13,juce::Colour(0xff78dcf3));
            srvArt::text(g,"Drum "+juce::String(hz*60,0)+" RPM",line,13,juce::Colour(0xffffbe65));
        }else srvArt::text(g,"Rotor "+juce::String(hz*60,0)+" RPM",line,13,juce::Colour(0xffffbe65));
        if(rotaryMicEditable())srvArt::text(g,rotarySeparate()?"Drag DRUM / HORN | scroll: distance":"Drag MIC: azimuth / height | scroll: distance",caption,11,muted);
    }
}
void SRVToneStudioAudioProcessorEditor::paint(juce::Graphics& g){
    g.fillAll(back);g.setColour(gold);g.fillRect(0,0,getWidth(),4);
    g.setColour(cream);g.setFont(juce::Font(juce::FontOptions(27.f).withStyle("Bold")));g.drawText("Vintage Blues Tone Studio",24,12,440,35,juce::Justification::centredLeft);
    srvArt::text(g,"v0.21.10  |  "+juce::String(proc.hostRate()/1000,1)+" kHz / "+juce::String(proc.hostBlock.load())+" samples",juce::Rectangle<float>(470,15,430,30),12,muted);
    srvArt::text(g,"IN",ioMeterIn.translated(-31,-2).withWidth(25).toFloat(),10,muted);
    srvArt::text(g,"OUT",ioMeterOut.translated(-31,-2).withWidth(25).toFloat(),10,muted);
    horizontalMeter(g,ioMeterIn,inputMeter);horizontalMeter(g,ioMeterOut,outputMeter);
    paintRig(g);paintWorkspace(g);
}
void SRVToneStudioAudioProcessorEditor::updateRotaryFrame(){
    if(page!=5)return;
    // Automation or a selector can change the cabinet aspect ratio without
    // rebuilding the editor controls. Keep the artwork and MIC hit test in sync.
    const bool dual=!legacy()&&rotaryModel()==2;
    if(dual!=rotaryDualLayout){endRotaryDrag();resized();repaint();return;}
    if(!dual||fullRig()||mx(lane,srv::enabled)<=.5f||mx(lane,srv::rotaryRoute)<=0||
       proc.value(srv::fxId(lane,srv::rotaryOn))<=.5f)return;
    auto& pose=rotaryDisplay[lane];const auto old=pose;
    pose.update(true,proc.rotorAngles[lane].load(),proc.hornAngles[lane].load());
    if(pose.drum!=old.drum||pose.horn!=old.horn)
        repaint(rotaryPicture.getSmallestIntegerContainer());
}
void SRVToneStudioAudioProcessorEditor::timerCallback(){
    const int phase=proc.matchStatus.load(std::memory_order_acquire);
    if(phase==3||phase==4){int expected=phase;if(proc.matchStatus.compare_exchange_strong(expected,0)){
        if(phase==3){const auto mask=proc.matchMask.load();for(int l=0;l<srv::laneCount;++l)if(mask&(1u<<l))setLevelTrim(l,proc.matchTrims[l].load());
            matchInfo.setText("Matched: fixed post-chain trims applied. Check main headroom.",juce::dontSendNotification);}
        else matchInfo.setText("No match: enable two audible chains and play continuously; trims unchanged.",juce::dontSendNotification);
    }}
    matchLevels.setButtonText((phase==1||phase==2)?"Cancel match":"Match levels");
    for(int l=0;l<srv::laneCount;++l){splitDisplay[l]=std::max(splitDisplay[l]*.84f,proc.laneInputs[l].load());preTrimDisplay[l]=std::max(preTrimDisplay[l]*.84f,proc.lanePreFader[l].load());}

    bool changes=lastMode!=(legacy()?0:1)||lastBoard!=(modular()?1:0)||lastAmp!=ampLayout()||lastAmpUi!=(page==2?ampUiModel():-1)||lastNam!=(namSelected()?1:0)||lastChain!=chainSignature()||(page==5&&(lastRotaryModel!=rotaryModel()||lastRotarySplit!=rotarySeparate()));
    if(lastProgram!=proc.getCurrentProgram()&&!preset.isPopupActive()&&!bank.isPopupActive()&&!juce::ModifierKeys::getCurrentModifiersRealtime().isAnyMouseButtonDown()){activeUser=juce::File();if(presetSelection.chosen&&!srvBrowser::showsArtist(bank.getSelectedId(),srvBrowser::factoryArtist(proc.getCurrentProgram()))&&bank.getSelectedId()!=srvBrowser::User)bank.setSelectedId(srvBrowser::Artists,juce::dontSendNotification);refreshPreset();changes=true;}
    bool popup=insertDevice.isPopupActive()||preset.isPopupActive()||bank.isPopupActive()||ampBackgroundMenu.isPopupActive()||cabBackgroundMenu.isPopupActive();
    for(auto& a:ampMenus)popup|=a.isPopupActive();for(auto& row:cabinetMenus)for(auto& c:row)popup|=c.isPopupActive();
    for(auto& c:controls)popup|=c->combo.isPopupActive();
    if(changes&&!popup&&!juce::ModifierKeys::getCurrentModifiersRealtime().isAnyMouseButtonDown())rebuildControls();
    if(page==4){
        bool original=proc.value(srv::fxId(lane,srv::spaceType))<.5f;
        for(auto& c:controls)if(c->group==2){if(c->id==srv::laneId(lane,srv::reverbType))c->combo.setEnabled(original);
            for(auto p:{srv::preDelay,srv::spaceSize,srv::spaceDamp,srv::spaceLow,srv::spaceHigh})if(c->id==srv::fxId(lane,p))c->slider.setEnabled(!original);}
    }
    inputMeter=std::max(inputMeter*.84f,proc.inputPeak.exchange(0));outputMeter=std::max(outputMeter*.84f,proc.outputPeak.exchange(0));
    for(int ch=0;ch<2;++ch)mainMeters[ch]=std::max(mainMeters[ch]*.84f,proc.mainOutputPeaks[ch].exchange(0));
    if(proc.getMainBusNumOutputChannels()<2)mainMeters[1]=0;
    if(page==0&&mixerView==0)for(auto& c:controls)if(c->id==srv::mainSpecs[srv::mainRight].id)c->slider.setEnabled(proc.getMainBusNumOutputChannels()>1);
    for(int i=0;i<srv::laneCount;++i){
        meter[i]=std::max(meter[i]*.84f,proc.lanePeaks[i].exchange(0));rotorAngle[i]=proc.rotorAngles[i].load();
        const bool full=proc.value(srv::fxId(i,srv::namOn))>.5f&&proc.value(srv::fxId(i,srv::namCab))>.5f&&proc.localReady(i,true);
        const bool animate=!legacy()&&!full&&mx(i,srv::enabled)>.5f&&mx(i,srv::rotaryRoute)>0&&proc.value(srv::fxId(i,srv::rotaryOn))>.5f;
        rotaryDisplay[i].update(animate,rotorAngle[i],proc.hornAngles[i].load());
    }
    dspMeter=std::max(dspMeter*.90f,proc.cpuPeak.exchange(0));mixMeter=std::max(mixMeter*.90f,proc.preMixPeak.exchange(0));
    const float reduction=proc.headroomMin.exchange(1);recentOverruns+=proc.overBudget.exchange(0);
    perfStatus.setColour(juce::Label::textColourId,dspMeter>.9f?gold:muted);
    perfStatus.setText("DSP "+juce::String(dspMeter*100,0)+"% | Peak "+juce::String(mixMeter,2)+" | Late "+juce::String(int(recentOverruns)),juce::dontSendNotification);
    perfStatus.setTooltip("Host: "+juce::String(proc.hostRate(),0)+" Hz, "+juce::String(proc.hostBlock.load())+" samples. Peak block budget, pre-protection peak, late blocks since editor opened. Auto protection gain: "+juce::String(reduction,3));
    if(page==0&&mixerView==1){
        modeledLoad.setText("Modeled device load (last block): "+juce::String(proc.modeledInputK.load(),1)+" kohm (before guitar pot)",juce::dontSendNotification);
        for(auto& c:controls)if(c->id==srv::inputId(srv::loadK))c->slider.setEnabled(proc.value(srv::inputId(srv::loadMode))<.5f);
    }
    if(page==1&&!modular()){
        const int drive=int(tone(lane,srv::pedal));
        if(lastLegacyPedalArt!=drive){lastLegacyPedalArt=drive;resized();}
    }
    syncModelControls();
    repaint();
}
void SRVToneStudioAudioProcessorEditor::Footswitch::paintButton(juce::Graphics& g,bool hover,bool down){
    auto r=getLocalBounds().toFloat();const bool on=getToggleState();auto c=r.getCentre();
    if(photoPad){
        // The face has its own registered LED; no duplicate dot on the pad.
        srvArt::text(g,on?"ON":"STBY",r,9.f,photoInk);
        if(hover){g.setColour(photoInk.withAlpha(.5f));g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(1),3,1);}return;
    }
    if(photoArt&&family>=0){photoArt->paintSwitch(g,r,family,on,hover,down,photoInk);return;}
    if(rack){
        auto btn=r.reduced(3.f,2.f);g.setColour(juce::Colour(0xff121719));g.fillRoundedRectangle(btn,3.f);
        g.setColour(hover||down?muted:line);g.drawRoundedRectangle(btn,3.f,1.f);
        auto rocker=juce::Rectangle<float>(btn.getX()+19.f,btn.getCentreY()-7.f,20.f,14.f);
        g.setGradientFill(juce::ColourGradient(juce::Colour(0xff434d4c),rocker.getX(),rocker.getY(),juce::Colour(0xff202626),rocker.getRight(),rocker.getBottom(),false));
        g.fillRoundedRectangle(rocker,2.f);g.setColour(juce::Colour(0xff63716f));g.drawRoundedRectangle(rocker,2.f,.8f);
        g.setColour(on?green:muted);g.drawLine(rocker.getCentreX()+(on?4.f:-4.f),rocker.getY()+3.f,rocker.getCentreX()+(on?4.f:-4.f),rocker.getBottom()-3.f,1.4f);
        g.setColour(on?juce::Colour(0xff6fce96):juce::Colour(0xff343b37));g.fillEllipse(btn.getX()+6.f,btn.getCentreY()-3.f,6.f,6.f);
        srvArt::text(g,on?"ON":"STBY",btn.withTrimmedLeft(41.f),11.f,on?cream:muted);return;
    }
    g.setColour(on?juce::Colour(0xfff95b46):juce::Colour(0xff392823));g.fillEllipse(c.x-3,c.y-17,6,6);
    if(on){g.setColour(juce::Colour(0xffed765c).withAlpha(.32f));g.drawEllipse(c.x-5,c.y-19,10,10,1);}
    if(family==7||family==9||family==2){
        auto pad=juce::Rectangle<float>(r.getX()+12.f,c.y-8.f,r.getWidth()-24.f,26.f);
        g.setGradientFill(juce::ColourGradient(juce::Colour(0xff414644),pad.getX(),pad.getY(),juce::Colour(0xff181c1b),pad.getRight(),pad.getBottom(),false));g.fillRoundedRectangle(pad,4.f);
        g.setColour(hover||down?muted:juce::Colour(0xff626b64));g.drawRoundedRectangle(pad,4.f,1.f);
        for(float yy=pad.getY()+4.f;yy<pad.getBottom()-2.f;yy+=4.f)g.drawHorizontalLine(int(yy),pad.getX()+8.f,pad.getRight()-8.f);
        srvArt::text(g,on?"ON":"STBY",pad,10.f,cream);return;
    }
    auto sw=juce::Rectangle<float>(c.x-10,c.y-7,20,20);
    if(family==6){
        g.setColour(juce::Colour(0xffb9c0b8));g.fillRoundedRectangle(sw,3.f);g.setColour(juce::Colour(0xff333a33));g.drawRoundedRectangle(sw,3.f,1.f);
        g.setColour(juce::Colour(0xff727b72));g.fillRoundedRectangle(sw.reduced(3.f),2.f);srvArt::text(g,on?"ON":"STBY",r.withWidth(35).withX(int(c.x)+13),10,cream);return;
    }
    g.setGradientFill(juce::ColourGradient(juce::Colour(0xffd6d4c8),sw.getX(),sw.getY(),juce::Colour(0xff666d6c),sw.getRight(),sw.getBottom(),false));
    g.fillEllipse(sw);g.setColour(juce::Colour(0xff272929));g.drawEllipse(sw,1.2f);
    g.setColour(hover||down?cream:juce::Colour(0xffb7b9b3));g.fillEllipse(sw.reduced(4));
    srvArt::text(g,on?"ON":"STBY",r.withWidth(35).withX(int(c.x)+13),10,cream);
}
void SRVToneStudioAudioProcessorEditor::chooseFile(bool saving){
    if(chooser)return;
    chooser=std::make_unique<juce::FileChooser>(saving?"Save rig":"Load rig",saving?currentPresetFolder():presetFolder(),"*.srvtone",true);
    const int flags=saving?(juce::FileBrowserComponent::saveMode|juce::FileBrowserComponent::canSelectFiles|juce::FileBrowserComponent::warnAboutOverwriting):(juce::FileBrowserComponent::openMode|juce::FileBrowserComponent::canSelectFiles);
    juce::Component::SafePointer<SRVToneStudioAudioProcessorEditor> safe(this);
    chooser->launchAsync(flags,[safe,saving](const juce::FileChooser& fc){
        if(!safe)return;auto file=fc.getResult();
        if(file!=juce::File()){
            bool ok=false;
            if(saving){
                bool appended=!file.hasFileExtension("srvtone");if(appended)file=file.withFileExtension("srvtone");
                if(!appended||!file.existsAsFile()){
                    // The chooser may export anywhere; keep a distinct library copy if outside.
                    juce::MemoryBlock b;safe->proc.getStateInformation(b);ok=b.getSize()>0&&file.replaceWithData(b.getData(),b.getSize());
                    if(ok){auto local=(file.getParentDirectory()==presetFolder()||file.isAChildOf(namPresetFolder()))?file:safe->currentPresetFolder().getNonexistentChildFile(file.getFileNameWithoutExtension(),".srvtone",false);
                        if(local==file||file.copyFileTo(local)){safe->activeUser=local;safe->presetSelection.explicitChoice();safe->bank.setSelectedId(userBank(local),juce::dontSendNotification);safe->search.clear();safe->refreshPreset();}
                        else ok=false;}
                }
            }else if(file.getSize()>0&&file.getSize()<=2*1024*1024){
                if(safe->loadUser(file)){
                    auto local=(file.getParentDirectory()==presetFolder()||file.isAChildOf(namPresetFolder()))?file:safe->currentPresetFolder().getNonexistentChildFile(file.getFileNameWithoutExtension(),".srvtone",false);
                    ok=local==file||file.copyFileTo(local);
                    if(ok){safe->activeUser=local;safe->presetSelection.explicitChoice();safe->bank.setSelectedId(userBank(local),juce::dontSendNotification);safe->search.clear();safe->refreshPreset();}
                }
            }
            safe->status.setText(ok?(saving?"Rig saved.":"Rig restored."):"Preset operation failed: check file and version.",juce::dontSendNotification);
        }
        juce::MessageManager::callAsync([safe]{if(safe)safe->chooser.reset();});
    });
}

void SRVToneStudioAudioProcessorEditor::chooseLocal(bool nam,int cab,bool full,int target){
    if(chooser||legacy())return;
    const int targetLane=target<0?lane:target;
    auto title=juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+targetLane))+(nam?" - load NAM":cab?" - load cabinet B IR":" - load cabinet A IR");
    chooser=std::make_unique<juce::FileChooser>(title,juce::File::getSpecialLocation(juce::File::userDocumentsDirectory),nam?"*.nam":"*.wav;*.aif;*.aiff;*.flac",true);
    juce::Component::SafePointer<SRVToneStudioAudioProcessorEditor> safe(this);
    chooser->launchAsync(juce::FileBrowserComponent::openMode|juce::FileBrowserComponent::canSelectFiles,[safe,nam,targetLane,cab,full](const juce::FileChooser& fc){
        if(!safe)return;auto file=fc.getResult();
        if(file!=juce::File())safe->status.setText(safe->proc.loadLocal(targetLane,nam,file,cab,full),juce::dontSendNotification);
        if(nam)safe->ampMenus[targetLane].invalidateModel();else safe->cabinetMenus[targetLane][cab].invalidateModel();safe->rebuildControls();
        juce::MessageManager::callAsync([safe]{if(safe)safe->chooser.reset();});
    });
}

void SRVToneStudioAudioProcessorEditor::syncModelControls(){
    if(page==1)for(auto& c:controls)if(c->toggle&&c->buttonChoices.size()==2){
        const auto text=c->buttonChoices[int(proc.value(c->id)>.5f)];if(c->button.getButtonText()!=text)c->button.setButtonText(text);
    }
    if(page==2){
        for(int id=10;id<11+srv::vintage::ModelCount;++id)ampMenus[lane].setItemEnabled(id,!legacy());
        modelButtons[0].setEnabled(!legacy());modelButtons[1].setEnabled(!legacy());
        ampMenus[lane].setTextWhenNothingSelected(namSelected()?juce::String(proc.localReady(lane,true)?"NAM capture (loaded)":"NAM capture (unavailable)"):juce::String());
        ampMenus[lane].syncModel(namSelected()?0:vintageSelected(lane)>0?11+vintageSelected(lane):sssSelected(lane)?10:bbSelected(lane)?11:1+int(tone(lane,srv::ampModel)));
        namLabel.setText(proc.localStatus(lane,true),juce::dontSendNotification);namLabel.setTooltip(namLabel.getText());modelButtons[2].setEnabled(namSelected()||proc.localReady(lane,true));
        for(auto& c:controls){
            const int model=lastAmpUi>=0?lastAmpUi:ampUiModel();
            bool ok=model!=srvAmp::Nam||c->id==srv::fxId(lane,srv::namCab)||c->id==srv::boardId(lane,srv::idleGateDb)||(c->group==0&&proc.localReady(lane,true));
            if(srvAmp::blackfaceModel(model)){
                if(c->id==srv::circuitId(lane,srv::ampCircuit))ok=!legacy();
                else if(c->group==2)ok=!legacy(); // hardware switches explicitly activate the circuit
                else if(c->id==srv::ampDetailId(lane))ok=ampLayout()==1;
                if(c->id==srv::laneId(lane,srv::mid)){
                    const bool adjustable=ampLayout()!=1||model==srvAmp::Twin||(model==srvAmp::Super&&proc.value(srv::circuitId(lane,srv::ampChannel))>.5f);
                    ok=ok&&adjustable;c->label.setText(adjustable?"Middle":"Mid (fixed)",juce::dontSendNotification);
                }
            }
            c->slider.setEnabled(ok);c->combo.setEnabled(ok);c->button.setEnabled(ok);c->label.setEnabled(ok);
            if(c->toggle&&c->buttonChoices.size()==2){
                const auto text=c->buttonChoices[int(proc.value(c->id)>.5f)];
                if(c->button.getButtonText()!=text)c->button.setButtonText(text);
            }
        }
    }
    if(page==3){
        if(cv(srv::cabMode)<=.5f)roomCabByLane[lane]=0;
        if(dragRoom&&(!nativeCabActive(dragCab)||roomCab()!=dragCab||cabinetModel(dragCab)!=dragRoomModel||proc.getCurrentProgram()!=dragRoomProgram))endMicDrag();
        if(roomView&&layoutRoomCab!=roomCab())resized();
        if(roomView){for(int i=0;i<2;++i){roomCabButtons[i].setEnabled(srvCabUi::enabled(cv(srv::cabMode)>.5f,i));roomCabButtons[i].setToggleState(i==roomCab(),juce::dontSendNotification);}}
        for(int i=0;i<2;++i){
            auto& menu=cabinetMenus[lane][i];for(int id=9;id<=srv::nativeCabCount+1;++id)menu.setItemEnabled(id,!legacy());menu.setTextWhenNothingSelected(proc.localReady(lane,false,i)?"IR loaded":"IR missing");menu.syncModel(irSelected(i)?0:cabinetModel(i)>=7?cabinetModel(i)+2:1+cabinetModel(i));menu.setEnabled(!fullRig());
            auto& label=i?irBLabel:irLabel;auto name=proc.localStatus(lane,false,i);
            if(proc.localReady(lane,false,i))name=(irSelected(i)?juce::String("Selected: "):juce::String("Stored, inactive: "))+name;
            label.setText(name,juce::dontSendNotification);label.setTooltip(name);
            modelButtons[3+i*2].setEnabled(!fullRig()&&!legacy());modelButtons[4+i*2].setEnabled(proc.localReady(lane,false,i)||irSelected(i));
            for(auto& b:micButtons[i])b.setEnabled(nativeCabActive(i));
        }
        for(auto& c:controls){
            bool ok=true;
            if(c->group>=3&&c->group<=6)ok=nativeCabActive((c->group-3)/2);
            else if(c->group==7)ok=nativeCabActive(0)||nativeCabActive(1);
            else if(c->group==8)ok=!fullRig()&&cv(srv::cabMode)>.5f;
            else if(c->id==srv::fxId(lane,srv::namCab))ok=namSelected();
            else if(c->id==srv::mixId(lane,srv::enabled))ok=!legacy();
            c->slider.setEnabled(ok);c->combo.setEnabled(ok);c->label.setEnabled(ok);
        }
    }
}
