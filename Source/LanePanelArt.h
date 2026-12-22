#pragma once
#include <JuceHeader.h>
#include "LanePanelLayout.h"
#include "AmpPhotoArt.h"
#include "PanelImages.h"
namespace srvLanePanel {
class Artwork {
    std::array<juce::Image,PanelCount> panels{};
public:
    void load(){
        using namespace SRVPanelImages;
        panels[Super]=juce::ImageCache::getFromMemory(super_png,super_pngSize);
        panels[Vibro]=juce::ImageCache::getFromMemory(vibro_png,vibro_pngSize);
        panels[Dumbo]=juce::ImageCache::getFromMemory(dumbo_png,dumbo_pngSize);
        panels[Major]=juce::ImageCache::getFromMemory(major_png,major_pngSize);
        panels[Twin]=juce::ImageCache::getFromMemory(twin_png,twin_pngSize);
        panels[Club]=juce::ImageCache::getFromMemory(club_png,club_pngSize);
        panels[Bluesbreaker]=juce::ImageCache::getFromMemory(bluesbreaker_png,bluesbreaker_pngSize);
        panels[Jtm100]=juce::ImageCache::getFromMemory(jtm100_png,jtm100_pngSize);
        panels[Champ5F1]=juce::ImageCache::getFromMemory(champ5f1_png,champ5f1_pngSize);
        panels[HD130]=juce::ImageCache::getFromMemory(hd130_png,hd130_pngSize);
        panels[AC30]=juce::ImageCache::getFromMemory(ac30_png,ac30_pngSize);
        panels[DualShowman]=juce::ImageCache::getFromMemory(dual_showman_png,dual_showman_pngSize);
        panels[SuperLead]=juce::ImageCache::getFromMemory(super_lead_png,super_lead_pngSize);
        panels[Filmo]=juce::ImageCache::getFromMemory(filmosound385_panel_png,filmosound385_panel_pngSize);
        panels[Silvertone]=juce::ImageCache::getFromMemory(silvertone1484_panel_png,silvertone1484_panel_pngSize).getClippedImage({62,163,1367,416});
        panels[SilverChamp]=juce::ImageCache::getFromMemory(silver_champ_png,silver_champ_pngSize);
        // Only Tweed uses the original photo crop. NAM is a clean metal panel.
        auto crop=[](int model){
            const auto& p=srvAmp::photo(model);auto im=srvAmp::loadPhoto(p.asset);
            return im.getClippedImage(srvAmp::at(p.middle,{0,0}));
        };
        panels[Tweed]=crop(srvAmp::Tweed);
    }
    void paint(juce::Graphics& g,juce::Rectangle<int> area,int model,bool on)const{
        juce::Graphics::ScopedSaveState state(g);
        const auto m=mapping(model);
        if(m.panel==Generic){
            const auto f=fit({area.getX(),area.getY(),area.getWidth(),area.getHeight()},1600,200);
            const auto r=srvAmp::at(f,{0,0}).toFloat();
            g.setGradientFill(juce::ColourGradient(juce::Colour(0xff343a3c),r.getX(),r.getY(),juce::Colour(0xff171b1d),r.getX(),r.getBottom(),false));
            g.fillRoundedRectangle(r,2.f);
            g.setColour(juce::Colour(0xff888f91));g.drawRoundedRectangle(r,2.f,.8f);
            for(float y=r.getY()+2;y<r.getBottom()-1;y+=2){g.setColour(juce::Colours::white.withAlpha(.035f));g.drawHorizontalLine(int(y),r.getX()+2,r.getRight()-2);}
            for(float x:{r.getX()+5,r.getRight()-5})for(float y:{r.getY()+4,r.getBottom()-4})srvArt::screw(g,x,y,1.65f);
            srvArt::text(g,"NAM CAPTURE",r.reduced(18.f,2.f),std::min(13.f,r.getHeight()*.50f),juce::Colour(0xffeee7d6));
            srvArt::powerLamp(g,r.getRight()-16.f,r.getCentreY(),std::min(4.f,r.getHeight()*.18f),on);
            return;
        }
        const auto& image=panels[m.panel];
        if(!image.isValid()){
            srvArt::chassis(g,area.toFloat(),juce::Colour(0xff262a2a),4);
            srvArt::text(g,srvAmp::title(model),area.toFloat(),11.f);
            return;
        }
        const auto f=fit({area.getX(),area.getY(),area.getWidth(),area.getHeight()},image.getWidth(),image.getHeight());
        const auto r=srvAmp::at(f,{0,0});
        g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
        g.setOpacity(1.f);g.drawImage(image,r.toFloat(),juce::RectanglePlacement(juce::RectanglePlacement::stretchToFit));
        // The tiny faceplate is a photographic overview, not editable knobs.
        // Cover the baked-on lamp when the lane is powered off; keep full photo contrast.
        if(m.lensDiameter>0&&!on){
            const float scale=float(r.getWidth())/float(image.getWidth());
            const float x=float(r.getX())+float(m.lampX)*scale,y=float(r.getY())+float(m.lampY)*scale;
            const float d=float(m.lensDiameter)*scale;
            g.setColour(juce::Colour(0xff29201d));g.fillEllipse(x-d*.5f,y-d*.5f,d,d);
            g.setColour(juce::Colour(0xff5b3430));g.fillEllipse(x-d*.36f,y-d*.36f,d*.72f,d*.72f);
        }
    }
};
}
