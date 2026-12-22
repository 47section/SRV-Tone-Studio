#pragma once
#include <JuceHeader.h>
#include "RotaryImages.h"
#include "RotaryViewLayout.h"
#include "DeviceArt.h"
#include "StudioRoomArt.h"
namespace srvRotaryUi {
class Artwork {
    juce::Image dualImage,singleImage,animatedCabinet,hornAtlas,drumAtlas;
    juce::Image geminiCabinet,geminiHornAtlas,geminiDrumAtlas;
    std::array<juce::Image,3> microphones;
    bool geminiAttempted=false;
    void drawMic(juce::Graphics& g,juce::Rectangle<float> r,const MicPose& m,bool guides)const{
        const auto p=micPoint(r,m.azimuth,m.height,m.slot);
        const float k=std::clamp(1.15f-(m.distance-.08f)*.24f,.72f,1.15f);
        const float h=std::min(65.f,r.getHeight()*.19f)*k;
        if(m.type>0&&m.type<=3){
            const auto& im=microphones[size_t(m.type-1)];
            if(im.isValid()){
                const float width=m.type==1?h*1.48f:h*float(im.getWidth())/float(im.getHeight());
                const float height=m.type==1?width*float(im.getHeight())/float(im.getWidth()):h;
                const float anchorX=m.type==1?.93f:m.type==2?.5f:srvRoom::condenserCapsuleX;
                const float anchorY=m.type==1?.29f:m.type==2?.25f:srvRoom::condenserCapsuleY;
                const bool flip=m.type==1&&p.x<r.getCentreX();
                const srvRoom::Box box{p.x-width*(flip?1.f-anchorX:anchorX),p.y-height*anchorY,width,height};
                srvRoom::sprite(g,im,box,flip);
            }
        }
        if(!guides)return;
        const auto colour=m.slot==1?juce::Colour(0xff78dcf3):m.slot==0?juce::Colour(0xffffbe65):juce::Colours::white;
        const auto handle=juce::Rectangle<float>(p.x-20,p.y-9,40,18);
        g.setColour(juce::Colour(0xe51b2023));g.fillRoundedRectangle(handle,3);
        g.setColour(colour.withAlpha(.9f));g.drawRoundedRectangle(handle,3,1.2f);
        srvArt::text(g,m.slot==0?"DRUM":m.slot==1?"HORN":"MIC",handle,10,colour);
    }
    bool geminiReady()const noexcept {
        return geminiCabinet.isValid()&&geminiCabinet.getWidth()==geminiPhotoCanvas.w&&geminiCabinet.getHeight()==geminiPhotoCanvas.h;
    }
    static bool atlasReady(const juce::Image& image,Sprite s) noexcept {
        return image.isValid()&&image.getWidth()==s.columns*s.w&&image.getHeight()==(s.frames/s.columns)*s.h;
    }
    static void spriteFrame(juce::Graphics& g,const juce::Image& atlas,juce::Rectangle<float> r,Sprite s,int frame,Canvas canvas){
        const int sx=(frame%s.columns)*s.w,sy=(frame/s.columns)*s.h;
        const auto d=juce::Rectangle<float>(r.getX()+r.getWidth()*s.x/float(canvas.w),r.getY()+r.getHeight()*s.y/float(canvas.h),
            r.getWidth()*s.w/float(canvas.w),r.getHeight()*s.h/float(canvas.h)).getSmallestIntegerContainer();
        g.drawImage(atlas,d.getX(),d.getY(),d.getWidth(),d.getHeight(),sx,sy,s.w,s.h);
    }
    static void sprite(juce::Graphics& g,const juce::Image& atlas,juce::Rectangle<float> r,Sprite s,float phase,Canvas canvas=classicCanvas){
        spriteFrame(g,atlas,r,s,frameIndex(phase,s.frames),canvas);
    }
    static juce::Point<float> point(juce::Rectangle<float> r,Point p){
        return {r.getX()+p.x*r.getWidth(),r.getY()+p.y*r.getHeight()};
    }
public:
    void load(){
        using namespace SRVRotaryImages;
        if(!microphones[0].isValid()){
            using namespace SRVStudioRoomImages;
            microphones[0]=juce::ImageCache::getFromMemory(mic_dynamic_png,mic_dynamic_pngSize);
            microphones[1]=juce::ImageCache::getFromMemory(mic_ribbon_png,mic_ribbon_pngSize);
            microphones[2]=srvRoom::condenserSprite(juce::ImageCache::getFromMemory(condense_png,condense_pngSize));
        }
        if(!dualImage.isValid())dualImage=juce::ImageCache::getFromMemory(dual_rotor_png,dual_rotor_pngSize);
        if(!singleImage.isValid())singleImage=juce::ImageCache::getFromMemory(single_rotor_png,single_rotor_pngSize);
        if(!animatedCabinet.isValid())animatedCabinet=juce::ImageCache::getFromMemory(animated_cabinet_png,animated_cabinet_pngSize);
        if(!hornAtlas.isValid())hornAtlas=juce::ImageCache::getFromMemory(horn_atlas_png,horn_atlas_pngSize);
        if(!drumAtlas.isValid())drumAtlas=juce::ImageCache::getFromMemory(drum_atlas_png,drum_atlas_pngSize);
    }
    void loadGemini(){
        if(geminiAttempted)return;
        geminiAttempted=true;
        using namespace SRVRotaryImages;
        if(!geminiCabinet.isValid())geminiCabinet=juce::ImageCache::getFromMemory(gemini_photo_base_png,gemini_photo_base_pngSize);
        if(!geminiHornAtlas.isValid())geminiHornAtlas=juce::ImageCache::getFromMemory(gemini_photo_horn_png,gemini_photo_horn_pngSize);
        if(!geminiDrumAtlas.isValid())geminiDrumAtlas=juce::ImageCache::getFromMemory(gemini_photo_drum_png,gemini_photo_drum_pngSize);
    }
    juce::Rectangle<float> pictureBounds(juce::Rectangle<int> area,bool dual)const{
        const auto b=fit(float(area.getWidth()),float(area.getHeight()),dual&&geminiReady()?geminiPhotoCanvas:classicCanvas);
        return {area.getX()+b.x,area.getY()+b.y,b.w,b.h};
    }
    static juce::Point<float> micPoint(juce::Rectangle<float> r,float azimuth,float height,int slot=-1){return point(r,micFor(azimuth,height,slot));}
    void paint(juce::Graphics& g,juce::Rectangle<float> r,bool dual,bool guides,bool active,bool micEditable,
               float drumAngle,float hornAngle,const std::array<MicPose,2>& poses,int count)const{
        juce::Graphics::ScopedSaveState state(g);
        const auto& image=dual?dualImage:singleImage;
        const bool portrait=dual&&geminiReady();
        const bool animated=dual&&animatedCabinet.isValid()&&hornAtlas.isValid()&&drumAtlas.isValid();
        if(portrait){
            g.setOpacity(1.f);g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
            g.drawImage(geminiCabinet,r,juce::RectanglePlacement(juce::RectanglePlacement::stretchToFit));
            if(atlasReady(geminiHornAtlas,geminiPhotoUpper))
                spriteFrame(g,geminiHornAtlas,r,geminiPhotoUpper,geminiSourceFrame(hornAngle),geminiPhotoCanvas);
            if(atlasReady(geminiDrumAtlas,geminiPhotoLower))
                spriteFrame(g,geminiDrumAtlas,r,geminiPhotoLower,geminiSourceFrame(drumAngle),geminiPhotoCanvas);
        }else if(animated){
            g.setOpacity(1.f);g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
            g.drawImage(animatedCabinet,r,juce::RectanglePlacement(juce::RectanglePlacement::stretchToFit));
            sprite(g,hornAtlas,r,upper,hornAngle);sprite(g,drumAtlas,r,lower,drumAngle);
        }else if(image.isValid()){g.setOpacity(1.f);g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
            g.drawImage(image,r,juce::RectanglePlacement(juce::RectanglePlacement::stretchToFit));}
        else srvArt::rotary(g,r,drumAngle,active,true);
        if(micEditable){
            // The cabinet is the background; the moving pickups are separate
            // photographic overlays. Guides affect interaction, not DSP.
            for(int i=0;i<count;++i)drawMic(g,r,poses[size_t(i)],guides);
        }
    }
};
}
