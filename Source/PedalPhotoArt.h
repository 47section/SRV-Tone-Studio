#pragma once
#include <JuceHeader.h>
#include "PedalImages.h"
#include "PedalPhotoLayout.h"
#include "DeviceArt.h"
namespace srvPedal {
inline juce::Rectangle<int> at(Rect r,juce::Point<int> p={0,0}){return {p.x+r.x,p.y+r.y,r.w,r.h};}
inline juce::Rectangle<float> fRect(Rect r,juce::Point<int> p={0,0}){return at(r,p).toFloat();}
inline juce::Colour ink(int device){return juce::Colour(style(device).ink);}
inline juce::Colour accent(int device){return juce::Colour(style(device).accent);}
inline juce::Image cut(const juce::Image& src,Rect crop,const juce::Path& clip){
    if(!src.isValid())return {};
    juce::Image result(juce::Image::ARGB,crop.w,crop.h,true);
    juce::Graphics g(result);g.reduceClipRegion(clip);g.setOpacity(1.f);g.drawImageAt(src,-crop.x,-crop.y);
    return result;
}
inline juce::Image roundCrop(const juce::Image& src,Rect crop){
    juce::Path p;p.addEllipse(0.f,0.f,float(crop.w),float(crop.h));return cut(src,crop,p);
}
// An image draw inherits the current fill opacity in JUCE. Never let a
// translucent shadow or outline affect the photograph. Draw the original
// masked pixels directly, so the graphics context can scale for the display.
inline void drawPhoto(juce::Graphics& g,const juce::Image& im,juce::Rectangle<float> area){
    juce::Graphics::ScopedSaveState state(g);
    g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
    g.setOpacity(1.f);
    g.drawImage(im,area,juce::RectanglePlacement(juce::RectanglePlacement::stretchToFit));
}
inline juce::Colour historicalInk(int d,int variant){return historical(d,variant)?(historicalDark(d,variant)?juce::Colour(0xfff4eddb):juce::Colour(0xff182521)):ink(d);}
class Artwork{
    std::array<juce::Image,FinishCount> cases;
    std::array<juce::Image,2> knobs,feet;
    std::array<juce::Image,6> classic,drives;std::array<juce::Image,5> rack;juce::Image vibePair;
    bool loaded=false;
public:
    void load(){
        if(loaded)return;loaded=true;
        using namespace SRVPedalImages;
        const auto sheet=juce::ImageCache::getFromMemory(enclosure_sheet_png,enclosure_sheet_pngSize);
        const auto metal=juce::ImageCache::getFromMemory(metal_enclosure_png,metal_enclosure_pngSize);
        const auto reference=juce::ImageCache::getFromMemory(pedal_reference_png,pedal_reference_pngSize);
        for(size_t i=0;i<shells.size();++i){
            const auto s=shells[i];const juce::Point<int> origin{-s.crop.x,-s.crop.y};
            juce::Path mask;mask.setUsingNonZeroWinding(true);
            mask.addRoundedRectangle(fRect(s.face,origin),i==Metal?30.f:15.f);
            mask.addRoundedRectangle(fRect(s.leftJack,origin),5.f);
            mask.addRoundedRectangle(fRect(s.rightJack,origin),5.f);
            mask.addEllipse(fRect(s.topJack,origin));
            cases[i]=cut(s.source==Sheet?sheet:metal,s.crop,mask);
        }
        classic[0]=juce::ImageCache::getFromMemory(classic_0_png,classic_0_pngSize);
        classic[1]=juce::ImageCache::getFromMemory(classic_1_png,classic_1_pngSize);
        classic[2]=juce::ImageCache::getFromMemory(classic_2_png,classic_2_pngSize);
        classic[3]=juce::ImageCache::getFromMemory(classic_3_png,classic_3_pngSize);
        classic[4]=juce::ImageCache::getFromMemory(classic_4_png,classic_4_pngSize);
        classic[5]=juce::ImageCache::getFromMemory(classic_5_png,classic_5_pngSize);
        drives[0]=juce::ImageCache::getFromMemory(drive_0_png,drive_0_pngSize);
        drives[1]=juce::ImageCache::getFromMemory(drive_1_png,drive_1_pngSize);
        drives[2]=juce::ImageCache::getFromMemory(drive_2_png,drive_2_pngSize);
        drives[3]=juce::ImageCache::getFromMemory(drive_3_png,drive_3_pngSize);
        drives[4]=juce::ImageCache::getFromMemory(drive_4_png,drive_4_pngSize);
        drives[5]=juce::ImageCache::getFromMemory(drive_5_png,drive_5_pngSize);
        rack[0]=juce::ImageCache::getFromMemory(rack_0_png,rack_0_pngSize);
        rack[1]=juce::ImageCache::getFromMemory(rack_1_png,rack_1_pngSize);
        rack[2]=juce::ImageCache::getFromMemory(rack_2_png,rack_2_pngSize);
        rack[3]=juce::ImageCache::getFromMemory(rack_3_png,rack_3_pngSize);
        rack[4]=juce::ImageCache::getFromMemory(rack_4_png,rack_4_pngSize);
        vibePair=juce::ImageCache::getFromMemory(vibe_pair_png,vibe_pair_pngSize);
        knobs[0]=roundCrop(reference,{224,258,92,92});
        knobs[1]=roundCrop(reference,{816,256,94,94});
        feet[0]=roundCrop(reference,{331,490,90,90});
        feet[1]=roundCrop(reference,{923,489,92,92});
    }
    // Render one bezel and lens, clipped to the measured lamp region.
    // The lamp never expands over the enclosure border or a nearby label.
    void paintLamp(juce::Graphics& g,juce::Rectangle<float> lens,bool on)const{
        if(lens.isEmpty())return;
        juce::Graphics::ScopedSaveState state(g);
        g.setColour(juce::Colour(0xff171918));g.fillEllipse(lens);
        g.setColour(juce::Colour(0xffaaa89e));g.drawEllipse(lens.reduced(.45f),.7f);
        const auto glass=lens.reduced(1.f);
        g.setColour(on?juce::Colour(0xffff4b33):juce::Colour(0xff533532));g.fillEllipse(glass);
        if(on&&glass.getWidth()>3.f){g.setColour(juce::Colour(0xffffc4a5));g.fillEllipse(glass.withSizeKeepingCentre(2.f,2.f).translated(-.4f,-.4f));}
    }
    void paintCase(juce::Graphics& g,juce::Rectangle<int> area,int device,int count,bool powered,bool on,const juce::String& name){
        if(area.isEmpty())return;
        const auto geo=powered?historicalCard(area.getWidth(),area.getHeight(),device,0,count):card(area.getWidth(),area.getHeight(),device,count,false);
        const auto p=area.getPosition();const auto s=style(device);
        juce::Graphics::ScopedSaveState state(g);
        const auto f=fRect(geo.face,p),outer=fRect(geo.outer,p);
        const auto& im=cases[s.finish];
        g.setColour(juce::Colours::black.withAlpha(.35f));g.fillRoundedRectangle(f.translated(1.5f,3.f),6.f);
        if(im.isValid())drawPhoto(g,im,outer);
        else srvArt::pedalShell(g,outer,device,s.dark?juce::Colour(0xff323637):juce::Colour(0xffc9c8bd));
        auto outline=f.reduced(5.f);outline.removeFromTop(float(geo.title.bottom()-geo.face.y+2));outline.removeFromBottom(5.f);
        g.setColour(accent(device).withAlpha(.82f));g.drawRoundedRectangle(outline,2.5f,1.2f);
        g.setColour(ink(device));
        g.setFont(juce::Font(juce::FontOptions(12.f).withStyle("Bold")));
        g.drawFittedText(name,at(geo.title,p),juce::Justification::centred,1);
        if(powered)paintLamp(g,fRect(geo.led,p),on);
    }
    void paintRack(juce::Graphics& g,juce::Rectangle<float> r,int model,juce::Colour fallback){
        if(r.isEmpty())return;
        const auto& im=rack[std::clamp(model,0,4)];
        if(!im.isValid()){srvArt::rackModule(g,r,fallback);return;}
        juce::Graphics::ScopedSaveState state(g);g.setOpacity(1.f);g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
        const int iw=im.getWidth(),ih=im.getHeight(),edge=std::max(1,srvUi::rackSourceEnd(iw));
        const int x=int(r.getX()),y=int(r.getY()),w=int(r.getWidth()),h=int(r.getHeight()),ear=std::min(srvUi::photoRackEnd,w/4);
        g.drawImage(im,x,y,ear,h,0,0,edge,ih);
        g.drawImage(im,x+ear,y,w-2*ear,h,edge,0,iw-2*edge,ih);
        g.drawImage(im,x+w-ear,y,ear,h,iw-edge,0,edge,ih);
    }
    void paintVibe(juce::Graphics& g,juce::Rectangle<int> r,bool on){
        const auto geo=vibeCard(r.getWidth(),r.getHeight());auto p=r.getPosition();
        if(vibePair.isValid())drawPhoto(g,vibePair,fRect(geo.outer,p));
        srvArt::text(g,"UNI-VIBE",fRect(geo.title,p),12.f,juce::Colour(0xffeee8db));
        paintLamp(g,fRect(geo.led,p),on);
    }
    void paintHistorical(juce::Graphics& g,juce::Rectangle<int> r,int device,int variant,int count,bool on,const juce::String& name){
        if(!historical(device,variant)){paintCase(g,r,device,count,true,on,name);return;}
        const juce::Image* im=device==2?&classic[0]:device==3?&classic[5]:device==4?&classic[variant==2?3:1]:device==5?&classic[2]:device==8?&classic[4]:device==6?&drives[0]:device==7?&drives[1]:device==9?&drives[2]:device==10?&drives[3]:device==11?&drives[4]:&drives[5];
        auto geo=historicalCard(r.getWidth(),r.getHeight(),device,variant,count);auto p=r.getPosition();
        if(im->isValid())drawPhoto(g,*im,fRect(geo.outer,p));
        else srvArt::pedalShell(g,fRect(geo.outer,p),device,juce::Colour(0xff686764));
        auto colour=historicalInk(device,variant);
        srvArt::text(g,name,fRect(geo.title,p),11.f,colour);
        paintLamp(g,fRect(geo.led,p),on);
    }
    bool paintKnob(juce::Graphics& g,int which,juce::Rectangle<float> area,float rotation,float maxDiameter=25.f)const{
        if(which<1||which>2)return false;const auto& im=knobs[size_t(which-1)];if(!im.isValid())return false;
        const auto c=area.getCentre();const float d=std::min(maxDiameter,std::min(area.getWidth(),area.getHeight())-3.f);
        if(d<5.f)return false;
        const auto rect=area.withSizeKeepingCentre(d,d);
        juce::Graphics::ScopedSaveState state(g);
        g.setColour(juce::Colours::black.withAlpha(.29f));g.fillEllipse(rect.translated(1.f,1.7f));
        const auto transform=juce::AffineTransform::scale(d/float(im.getWidth()),d/float(im.getHeight()))
            .translated(rect.getX(),rect.getY()).rotated(rotation,c.x,c.y);
        g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
        g.setOpacity(1.f);g.drawImageTransformed(im,transform);
        return true;
    }
    void paintSwitch(juce::Graphics& g,juce::Rectangle<float> bounds,int device,bool on,bool hover,bool down,juce::Colour faceInk)const{
        juce::Graphics::ScopedSaveState state(g);
        const auto s=style(device);const auto& im=feet[size_t(s.knob-1)];
        auto r=bounds.reduced(1.f);auto label=r.removeFromBottom(std::min(11.f,r.getHeight()*.32f));
        const float diameter=std::max(1.f,std::min(22.f,std::min(r.getWidth(),r.getHeight())-2.f));
        const auto button=r.withSizeKeepingCentre(diameter,diameter).translated(0.f,down?.7f:0.f);
        if(im.isValid())drawPhoto(g,im,button);
        else {
            g.setGradientFill(juce::ColourGradient(juce::Colour(0xffdeded5),button.getX(),button.getY(),
                juce::Colour(0xff686e6c),button.getRight(),button.getBottom(),false));
            g.fillEllipse(button);g.setColour(juce::Colour(0xff414645));g.drawEllipse(button,1.f);
            g.drawEllipse(button.reduced(4.f),1.f);
        }
        if(hover){g.setColour(juce::Colours::white.withAlpha(.35f));g.drawEllipse(button,1.2f);}
        srvArt::text(g,on?"ON":"STBY",label,9.f,faceInk);
    }
};
}
