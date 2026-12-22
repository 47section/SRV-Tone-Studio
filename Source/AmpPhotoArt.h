#pragma once
#include <JuceHeader.h>
#include "AmpImages.h"
#include "HeadShellImages.h"
#include "AmpPanelLayout.h"
#include "DeviceArt.h"

namespace srvAmp {
inline juce::Image loadPhoto(Asset a) {
    using namespace SRVAmpImages;
    switch(a){
        case SuperImage:return juce::ImageCache::getFromMemory(blackface_super_png,blackface_super_pngSize);
        case VibroImage:return juce::ImageCache::getFromMemory(vibroverb15_png,vibroverb15_pngSize);
        case TweedImage:return juce::ImageCache::getFromMemory(tweed4x_png,tweed4x_pngSize);
        case DumboImage:return juce::ImageCache::getFromMemory(dumbo_triple_s_png,dumbo_triple_s_pngSize);
        case MajorImage:return juce::ImageCache::getFromMemory(marsmajor_png,marsmajor_pngSize);
        case TwinImage:return juce::ImageCache::getFromMemory(twinverb_png,twinverb_pngSize);
        case ClubImage:return juce::ImageCache::getFromMemory(marscub_png,marscub_pngSize);
        case AC30Image:return juce::ImageCache::getFromMemory(ac30_png,ac30_pngSize);
        case ShowmanImage:return juce::ImageCache::getFromMemory(dual_showman_png,dual_showman_pngSize);
        case MusicManImage:return juce::ImageCache::getFromMemory(hd130_png,hd130_pngSize);
        case FilmoImage:return juce::ImageCache::getFromMemory(filmosound385_png,filmosound385_pngSize);
        case SilvertoneImage:return juce::ImageCache::getFromMemory(silvertone1484_png,silvertone1484_pngSize);
        default:return juce::ImageCache::getFromMemory(generic_png,generic_pngSize);
    }
}
inline juce::Rectangle<int> at(Rect r,juce::Point<int> origin){
    return {origin.x+r.x,origin.y+r.y,r.w,r.h};
}
inline juce::Colour ink(PlateStyle s){return s==BlackPlate?juce::Colour(0xffede7d5):juce::Colour(0xff20201d);}
inline juce::Colour metal(PlateStyle s){
    if(s==BlackPlate)return juce::Colour(0xff17191b);
    if(s==BrassPlate)return juce::Colour(0xffb49a65);
    if(s==TweedPlate)return juce::Colour(0xffaaa79d);
    return juce::Colour(0xffb6b6b0);
}
// The summary view deliberately uses the old front-panel crops. The full
// amplifier uses complete, matched photographic shells with no sliced texture.
inline juce::Image loadShell(ShellAsset a){
    using namespace SRVHeadShellImages;
    switch(a){
        case Sh_ac30:return juce::ImageCache::getFromMemory(ac30_head_png,ac30_head_pngSize);
        case Sh_black_champ:return juce::ImageCache::getFromMemory(black_champ_head_png,black_champ_head_pngSize);
        case Sh_bluesbreaker:return juce::ImageCache::getFromMemory(bluesbreaker_head_png,bluesbreaker_head_pngSize);
        case Sh_boutique:return juce::ImageCache::getFromMemory(boutique_head_png,boutique_head_pngSize);
        case Sh_champ:return juce::ImageCache::getFromMemory(champ_head_png,champ_head_pngSize);
        case Sh_club:return juce::ImageCache::getFromMemory(club_head_png,club_head_pngSize);
        case Sh_hd130:return juce::ImageCache::getFromMemory(hd130_head_png,hd130_head_pngSize);
        case Sh_major:return juce::ImageCache::getFromMemory(major_head_png,major_head_pngSize);
        case Sh_nam:return juce::ImageCache::getFromMemory(nam_head_png,nam_head_pngSize);
        case Sh_plexi:return juce::ImageCache::getFromMemory(plexi_head_png,plexi_head_pngSize);
        case Sh_showman_reverb:return juce::ImageCache::getFromMemory(showman_reverb_head_png,showman_reverb_head_pngSize);
        case Sh_singer:return juce::ImageCache::getFromMemory(singer_head_png,singer_head_pngSize);
        case Sh_super:return juce::ImageCache::getFromMemory(super_head_png,super_head_pngSize);
        case Sh_tweed:return juce::ImageCache::getFromMemory(tweed_head_png,tweed_head_pngSize);
        case Sh_twin:return juce::ImageCache::getFromMemory(twin_head_png,twin_head_pngSize);
        case Sh_filmo:return juce::ImageCache::getFromMemory(filmosound385_shell_png,filmosound385_shell_pngSize);
        case Sh_silver:return juce::ImageCache::getFromMemory(silvertone1484_shell_png,silvertone1484_shell_pngSize);
        default:return {};
    }
}
inline void paintBase(juce::Graphics& g,const juce::Image& image,const PhotoSpec& spec,const Geometry& geo,juce::Point<int> origin,int model){
    const auto o=at(geo.outer,origin).toFloat();
    if(image.isValid()){
        // One complete raster drawn at full opacity. Handles, corners, piping
        // and all tolex share the same perspective and scaling, with no seam.
        g.setOpacity(1.f);
        g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
        g.drawImage(image,o,juce::RectanglePlacement(juce::RectanglePlacement::stretchToFit));
    }else srvArt::ampHeadShell(g,o,model<=Club?model:0);
    // The new photographs already contain the blank metal plate.
    // Only the invalid-asset fallback draws a replacement, clipped inside
    // the registered face. Nothing is stretched, shaded or painted outside.
    auto r=at(geo.plate,origin).toFloat();
    if(!image.isValid()){
        juce::Graphics::ScopedSaveState state(g);
        g.reduceClipRegion(at(geo.plate,origin));
        g.setColour(metal(spec.plate));g.fillRoundedRectangle(r,2.f);
    }
    const auto name=at(geo.name,origin).toFloat();
    if(!name.isEmpty())srvArt::text(g,title(model),name,12.f,ink(spec.plate));
}
inline void paintPower(juce::Graphics& g,const PhotoSpec& spec,const Geometry& geo,juce::Point<int> origin,bool on){
    juce::Graphics::ScopedSaveState state(g);
    g.reduceClipRegion(at(geo.power,origin));
    const auto lamp=at(geo.power,origin).toFloat();
    srvArt::powerLamp(g,lamp.getCentreX(),lamp.getY()+10.f,7.f,on);
    srvArt::text(g,on?"ON":"OFF",lamp.withTrimmedTop(20.f).withHeight(14.f),10.f,ink(spec.plate));
}
}
