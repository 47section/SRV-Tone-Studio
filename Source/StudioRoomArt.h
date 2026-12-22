#pragma once
#include <JuceHeader.h>
#include "StudioRoomImages.h"
#include "StudioRoomLayout.h"
#include "DeviceArt.h"
#include <initializer_list>

namespace srvRoom {
inline juce::Rectangle<float> rect(Box b){return {b.x,b.y,b.w,b.h};}
inline void sprite(juce::Graphics& g,const juce::Image& im,Box b,bool flip=false){
    if(!im.isValid())return;
    auto transform=juce::AffineTransform::scale((flip?-1.f:1.f)*b.w/float(im.getWidth()),b.h/float(im.getHeight()))
        .translated(b.x+(flip?b.w:0.f),b.y);
    g.drawImageTransformed(im,transform);
}
inline void shadow(juce::Graphics& g,float x,float y,float rx,float ry,float alpha){
    juce::Graphics::ScopedSaveState state(g);
    g.addTransform(juce::AffineTransform::scale(rx,ry).translated(x,y));
    const auto ink=juce::Colour(0xff170e09);
    juce::ColourGradient gradient(ink.withAlpha(alpha),0.f,0.f,ink.withAlpha(0.f),1.f,0.f,true);
    gradient.addColour(.45,ink.withAlpha(alpha*.65f));g.setGradientFill(gradient);
    g.fillEllipse(-1.f,-1.f,2.f,2.f);
}
inline void rod(juce::Graphics& g,Point a,Point b,float w){
    g.setColour(juce::Colour(0xff100e0d));g.drawLine(a.x,a.y,b.x,b.y,w+2.f);
    g.setColour(juce::Colour(0xff2a2724));g.drawLine(a.x,a.y,b.x,b.y,w);
    g.setColour(juce::Colour(0xff655b50));g.drawLine(a.x-1.3f,a.y-1.f,b.x-1.3f,b.y-1.f,w*.42f);
    g.setColour(juce::Colour(0xffa28b70));g.drawLine(a.x-1.9f,a.y-1.4f,b.x-1.9f,b.y-1.4f,w*.13f);
}
inline void joint(juce::Graphics& g,Point p,float r){
    g.setGradientFill(juce::ColourGradient(juce::Colour(0xff80766a),p.x-r*.4f,p.y-r*.4f,
                                          juce::Colour(0xff141311),p.x+r,p.y+r,true));
    auto b=juce::Rectangle<float>(p.x-r,p.y-r,r*2.f,r*2.f);g.fillEllipse(b);
    g.setColour(juce::Colour(0xff171412));g.drawEllipse(b,1.5f);
    g.setColour(juce::Colour(0xff9c9184));g.fillEllipse(p.x-r*.23f,p.y-r*.23f,r*.46f,r*.46f);
}
// Isolate the original condenser photo at render time. The image is embedded
// losslessly; the mask follows the grille, body, suspension and side joint.
inline juce::Image condenserSprite(const juce::Image& source){
    if(!source.isValid())return {};
    constexpr int x=condenserCrop.x,y=condenserCrop.y,w=condenserCrop.w,h=condenserCrop.h;
    juce::Path mask;mask.setUsingNonZeroWinding(true);
    // Body / grille and connector.
    mask.startNewSubPath(511.f,100.f);mask.quadraticTo(511.f,73.f,536.f,72.f);
    mask.lineTo(615.f,72.f);mask.quadraticTo(641.f,73.f,641.f,100.f);
    mask.lineTo(638.f,241.f);mask.lineTo(630.f,475.f);mask.quadraticTo(630.f,509.f,615.f,525.f);
    mask.lineTo(603.f,538.f);mask.lineTo(596.f,540.f);mask.lineTo(594.f,579.f);
    mask.lineTo(558.f,580.f);mask.lineTo(554.f,539.f);mask.lineTo(544.f,534.f);
    mask.quadraticTo(520.f,520.f,518.f,480.f);mask.lineTo(513.f,244.f);mask.closeSubPath();
    // Photographic suspension arms and tension cords; leave clear gaps.
    auto trace=[&](std::initializer_list<juce::Point<float>> pts,float width){
        juce::Path wire;auto i=pts.begin();if(i==pts.end())return;
        wire.startNewSubPath(*i);for(++i;i!=pts.end();++i)wire.lineTo(*i);
        juce::Path stroke;juce::PathStrokeType(width,juce::PathStrokeType::curved,juce::PathStrokeType::rounded).createStrokedPath(stroke,wire);mask.addPath(stroke);
    };
    trace({{479.f,303.f},{475.f,336.f},{485.f,420.f},{479.f,484.f},{471.f,550.f}},12.f);
    trace({{492.f,303.f},{497.f,363.f},{502.f,413.f},{493.f,488.f},{476.f,544.f}},9.f);
    trace({{673.f,304.f},{677.f,336.f},{666.f,420.f},{672.f,484.f},{680.f,550.f}},12.f);
    trace({{660.f,303.f},{654.f,363.f},{650.f,413.f},{660.f,488.f},{675.f,544.f}},9.f);
    trace({{478.f,300.f},{576.f,380.f},{672.f,300.f}},7.f);
    trace({{475.f,544.f},{576.f,478.f},{679.f,551.f}},8.f);
    trace({{478.f,419.f},{670.f,419.f}},16.f);
    trace({{486.f,426.f},{576.f,479.f},{669.f,426.f}},6.f);
    trace({{490.f,543.f},{576.f,478.f},{671.f,544.f}},5.f);
    // Side joint and adapter. The virtual stand replaces the original base.
    mask.addRoundedRectangle(juce::Rectangle<float>(666.f,397.f,76.f,48.f),15.f);
    mask.addRoundedRectangle(juce::Rectangle<float>(693.f,427.f,51.f,66.f),10.f);
    mask.addRoundedRectangle(juce::Rectangle<float>(699.f,485.f,39.f,10.f),3.f);
    mask.applyTransform(juce::AffineTransform::translation(-float(x),-float(y)));
    juce::Image result(juce::Image::ARGB,w,h,true);juce::Graphics cut(result);
    cut.reduceClipRegion(mask);cut.drawImageAt(source,-x,-y);return result;
}
// User room photographs use different wall/floor lines. Register that
// landmark independently of microphone geometry and avoid cabinet feet on walls.
inline void paintRegisteredBackground(juce::Graphics& g,const juce::Image& image,juce::Rectangle<float> area,int choice,float target){
    if(!image.isValid()||area.isEmpty())return;
    constexpr float source[]{0.f,.875f,.78f,.79f,.74f,.814f,.914f,.76f,.765f};
    const float seam=source[std::clamp(choice,0,8)];
    if(seam<=0){g.drawImage(image,area,juce::RectanglePlacement(juce::RectanglePlacement::stretchToFit));return;}
    target=std::clamp(target,.38f,.92f);
    int split=std::clamp(int(seam*image.getHeight()),1,image.getHeight()-1);
    int top=image.getHeight()-split;
    int ay=area.getY(),ax=area.getX(),aw=area.getWidth(),ah=area.getHeight(),dy=int(ah*target);
    g.setOpacity(1.f);g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
    g.drawImage(image,ax,ay,aw,dy,0,0,image.getWidth(),split);
    g.drawImage(image,ax,ay+dy,aw,ah-dy,0,split,image.getWidth(),top);
}
class Renderer {
    juce::Image background,originalBackground,base,dynamic,ribbon,condenser,backdrop;
    std::array<juce::Image,20> cabinets;
    bool loaded=false,cachedPreview=false;
    int cachedModel=-1,backgroundChoice=0;
    void prepareBackdrop(int w,int h,int model,bool preview){
        if(backdrop.isValid()&&backdrop.getWidth()==w&&backdrop.getHeight()==h&&cachedModel==model&&cachedPreview==preview)return;
        cachedModel=model;cachedPreview=preview;
        backdrop=juce::Image(juce::Image::RGB,w,h,true);
        juce::Graphics g(backdrop);
        g.fillAll(juce::Colour(0xff211c17));g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
        g.addTransform(juce::AffineTransform::scale(float(w)/designW,float(h)/designH));
        if(backgroundChoice>0)paintRegisteredBackground(g,background,{0,0,designW,designH},backgroundChoice,rugBack/designH);else sprite(g,background,{0,0,designW,designH});
        if(preview){
            const auto c=cabinet(model);auto b=c.image;
            shadow(g,b.x+b.w*.5f,cabFloor,b.w*.51f,13.f,.64f);
            if(c.photo&&cabinets[c.model].isValid())sprite(g,cabinets[c.model],b);
            else srvArt::cab(g,rect(b),c.model,35.f,true,0,false);
        }
    }
    void drawMic(juce::Graphics& g,const MicGeometry& m)const{
        const auto b=m.stand;const float k=m.scale;
        shadow(g,m.base.x,m.base.y+18.f*k,b.w*.65f,b.h*.38f,.46f);
        if(base.isValid())sprite(g,base,b);
        else {rod(g,m.base,{m.base.x-70.f*k,m.base.y+25.f*k},7.f*k);rod(g,m.base,{m.base.x+70.f*k,m.base.y+25.f*k},7.f*k);}
        const Point socket{m.base.x,b.y+b.h*.05f};
        rod(g,socket,m.pivot,8.5f*k);
        rod(g,{m.pivot.x,m.pivot.y+std::min(52.f*k,(socket.y-m.pivot.y)*.47f)},m.pivot,5.8f*k);
        float dx=m.mount.x-m.pivot.x,dy=m.mount.y-m.pivot.y,len=std::max(1.f,std::hypot(dx,dy));
        rod(g,{m.pivot.x-dx/len*50.f*k,m.pivot.y-dy/len*50.f*k},m.mount,7.5f*k);
        joint(g,m.pivot,12.f*k);joint(g,m.mount,8.f*k);
        const auto im=m.type==0?dynamic:m.type==1?ribbon:condenser;
        if(im.isValid())sprite(g,im,m.image,m.flip);
        else{
            auto r=rect(m.image);srvArt::chassis(g,r,juce::Colour(0xffb0aaa0),8.f);
            auto grille=r.reduced(5.f).removeFromTop(r.getHeight()*.43f);
            srvArt::grill(g,grille,juce::Colour(0xff676c68));
            g.setColour(juce::Colour(0xff303638));g.drawRoundedRectangle(r.reduced(2.f),7.f,2.f);
        }
    }
    static void marker(juce::Graphics& g,const MicGeometry& m,bool focused){
        const auto colour=m.slot==0?juce::Colour(0xffa6dff6):juce::Colour(0xfff6cc88);
        const float radius=focused?26.f:20.f;
        if(focused){
            g.setColour(colour.withAlpha(.8f));g.drawLine(m.face.x,m.face.y,m.capsule.x,m.capsule.y,2.f);
            g.drawEllipse(m.face.x-6.f,m.face.y-6.f,12.f,12.f,2.f);
        }
        auto ring=juce::Rectangle<float>(m.capsule.x-radius,m.capsule.y-radius,2.f*radius,2.f*radius);
        g.setColour(juce::Colour(0xff14120f).withAlpha(.8f));g.drawEllipse(ring,focused?5.f:3.5f);
        g.setColour(colour);g.drawEllipse(ring,focused?3.f:2.f);
        auto tag=juce::Rectangle<float>(m.capsule.x-29.f,m.capsule.y-radius-34.f,58.f,29.f);
        g.setColour(juce::Colour(0xff191612).withAlpha(.94f));g.fillRoundedRectangle(tag,5.f);
        srvArt::text(g,m.slot==0?"M1":"M2",tag,24.f,colour);
    }
    static void depthMarker(juce::Graphics& g,const MicGeometry& m,bool focused){
        const auto colour=m.slot==0?juce::Colour(0xffa6dff6):juce::Colour(0xfff6cc88);
        const float x=m.base.x,y=m.base.y,r=focused?31.f:27.f;
        auto ring=juce::Rectangle<float>(x-r,y-r,2*r,2*r);
        g.setColour(juce::Colour(0xff161511).withAlpha(.86f));g.fillEllipse(ring);
        g.setColour(colour);g.drawEllipse(ring,focused?3.5f:2.5f);
        g.drawLine(x,y-16.f,x,y+16.f,3.f);
        for(float sign:{-1.f,1.f}){
            g.drawLine(x,y+sign*16.f,x-9.f,y+sign*7.f,3.f);
            g.drawLine(x,y+sign*16.f,x+9.f,y+sign*7.f,3.f);
        }
        auto tag=juce::Rectangle<float>(x-58.f,y-r-33.f,116.f,28.f);
        g.setColour(juce::Colour(0xff191612).withAlpha(.94f));g.fillRoundedRectangle(tag,5.f);
        srvArt::text(g,juce::String(m.slot==0?"M1  ":"M2  ")+juce::String(m.depth+2.f,1)+" cm",tag,22.f,colour);
    }
public:
    void load(){
        if(loaded)return;loaded=true;
        using namespace SRVStudioRoomImages;
        background=originalBackground=juce::ImageCache::getFromMemory(studio_background_png,studio_background_pngSize);
        base=juce::ImageCache::getFromMemory(stand_base_png,stand_base_pngSize);
        dynamic=juce::ImageCache::getFromMemory(mic_dynamic_png,mic_dynamic_pngSize);
        ribbon=juce::ImageCache::getFromMemory(mic_ribbon_png,mic_ribbon_pngSize);
        condenser=condenserSprite(juce::ImageCache::getFromMemory(condense_png,condense_pngSize));
        cabinets[0]=juce::ImageCache::getFromMemory(cab_american_4x10_png,cab_american_4x10_pngSize);
        cabinets[1]=juce::ImageCache::getFromMemory(cab_american_1x15_png,cab_american_1x15_pngSize);
        cabinets[2]=juce::ImageCache::getFromMemory(cab_boutique_4x12_png,cab_boutique_4x12_pngSize);
        cabinets[4]=juce::ImageCache::getFromMemory(cab_british_4x12_png,cab_british_4x12_pngSize);
        cabinets[3]=juce::ImageCache::getFromMemory(cab_american_2x12_png,cab_american_2x12_pngSize);
        cabinets[5]=juce::ImageCache::getFromMemory(cab_rotary_1x10_png,cab_rotary_1x10_pngSize);
        cabinets[7]=juce::ImageCache::getFromMemory(cab_greenback_4x12_png,cab_greenback_4x12_pngSize);
        cabinets[8]=juce::ImageCache::getFromMemory(cab_tweed_1x8_png,cab_tweed_1x8_pngSize);
        cabinets[9]=juce::ImageCache::getFromMemory(cab_jbl_2x12_png,cab_jbl_2x12_pngSize);
        cabinets[10]=juce::ImageCache::getFromMemory(cab_alnico_2x12_png,cab_alnico_2x12_pngSize);
        cabinets[11]=juce::ImageCache::getFromMemory(cab_jbl_2x15_png,cab_jbl_2x15_pngSize);
        cabinets[12]=juce::ImageCache::getFromMemory(cab_blackface_1x8_png,cab_blackface_1x8_pngSize);
        cabinets[13]=cabinets[7];cabinets[14]=juce::ImageCache::getFromMemory(cab_g12h_slant_4x12_png,cab_g12h_slant_4x12_pngSize);cabinets[15]=cabinets[7];cabinets[16]=cabinets[11];cabinets[17]=cabinets[3];cabinets[18]=cabinets[1];cabinets[19]=cabinets[3];
    }
    void setBackground(const juce::Image& image,int choice){load();background=image.isValid()?image:originalBackground;backgroundChoice=image.isValid()?choice:0;backdrop=juce::Image();}
    void paintCabinet(juce::Graphics& g,juce::Rectangle<int> area,int model)const{
        if(area.isEmpty()||model<0||model==6||model>=20)return;
        juce::Graphics::ScopedSaveState state(g);g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
        const auto& im=cabinets[size_t(model)];
        if(im.isValid())g.drawImageWithin(im,area.getX(),area.getY(),area.getWidth(),area.getHeight(),juce::RectanglePlacement(juce::RectanglePlacement::centred));
        else {
            auto c=cabinet(model);const float scale=std::min(area.getWidth()/c.image.w,area.getHeight()/c.image.h);
            auto b=area.toFloat().withSizeKeepingCentre(c.image.w*scale,c.image.h*scale);
            srvArt::cab(g,b,model,35.f,true,0,false);
        }
    }
    void paint(juce::Graphics& g,juce::Rectangle<int> area,int model,bool preview,bool editable,
               const std::array<MicGeometry,2>& poses,int focus,bool guides,const juce::String& notice){
        if(area.isEmpty())return;
        prepareBackdrop(area.getWidth(),area.getHeight(),model,preview);
        juce::Graphics::ScopedSaveState state(g);
        g.reduceClipRegion(area);g.drawImageAt(backdrop,area.getX(),area.getY());
        if(editable&&preview){
            juce::Graphics::ScopedSaveState room(g);
            g.addTransform(juce::AffineTransform::scale(float(area.getWidth())/designW,float(area.getHeight())/designH)
                               .translated(float(area.getX()),float(area.getY())));
            g.setImageResamplingQuality(juce::Graphics::mediumResamplingQuality);
            for(int i:depthOrder(poses))drawMic(g,poses[i]);
            if(guides){marker(g,poses[1-focus],false);marker(g,poses[focus],true);depthMarker(g,poses[1-focus],false);depthMarker(g,poses[focus],true);}
        }
        if(notice.isNotEmpty()){
            auto bar=area.toFloat().reduced(12.f).removeFromTop(32.f);
            g.setColour(juce::Colour(0xff181512).withAlpha(.92f));g.fillRoundedRectangle(bar,4.f);
            srvArt::text(g,notice,bar,13.f,srvArt::ivory);
        }
        g.setColour(juce::Colour(0xff78634d));g.drawRect(area,1);
    }
};
}
