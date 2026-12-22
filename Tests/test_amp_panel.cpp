#include "../Source/AmpPanelLayout.h"
#include <cassert>
#include <iostream>
#include <set>
using namespace srvAmp;
bool overlaps(Rect a,Rect b){
    return a.w>0&&a.h>0&&b.w>0&&b.h>0&&a.x<b.right()&&b.x<a.right()&&a.y<b.bottom()&&b.y<a.bottom();
}
int main(){
    constexpr std::array<Asset,Filmosound385> expected{{SuperImage,VibroImage,TweedImage,DumboImage,MajorImage,DumboImage,TwinImage,ClubImage,GenericImage,DumboImage,MajorImage,MajorImage,TweedImage,MusicManImage,AC30Image,ShowmanImage,MajorImage,TwinImage,MajorImage,MajorImage,MajorImage,ShowmanImage}};
    for(int model=0;model<Filmosound385;++model){
        assert(photo(model).asset==expected[model]);
        const auto& p=photo(model);
        for(auto r:{p.top,p.middle,p.lower})assert((Rect{0,0,1344,756}.contains(r)&&r.w>0&&r.h>0));
        assert(p.top.w==p.middle.w&&p.lower.w==p.middle.w);
        assert(p.top.h<=151);
        assert(p.insetLeft+p.insetRight<p.middle.w);
        int knobs=0,trims=0;
        std::set<srv::Param> seen;
        for(auto tone:toneOrder)if(showToneParam(model,tone)){
            assert(seen.insert(tone).second);
            if(faceKnob(model,tone))++knobs;else ++trims;
        }
        if(model<=Bluesbreaker)assert(knobs+trims==(model==Nam?0:(model==Sss002||model==Bluesbreaker)?8:9));else assert(knobs+trims>=4&&knobs+trims<=8);
        if(model==Nam)assert(knobs==0);
        else if(model<=Bluesbreaker) assert(knobs>=3&&knobs<=6);else assert(knobs>=1&&knobs<=6);
        assert(!faceKnob(model,srv::sag)&&!faceKnob(model,srv::bias)&&!faceKnob(model,srv::blend));
        if(blackfaceModel(model))assert(!faceKnob(model,srv::master)&&!faceKnob(model,srv::presence));
    }
    for(int i=0;i<8;++i)assert(uiModel(i,false,false)==i);
    assert(uiModel(SteelClean,false,true)==Sss002);
    assert(uiModel(SteelClean,true,true)==Nam);
    assert(uiModel(Club,false,false,true)==Bluesbreaker&&uiModel(Club,true,false,true)==Nam);
    assert(uiModel(-1,false,false)==Nam&&uiModel(99,false,false)==Nam);
    int cases=0,knobChecks=0,switchChecks=0;
    for(int w=1200;w<=1600;w+=10)for(int h=950;h<=1200;h+=10)for(int model=0;model<ModelCount;++model){
        const int bw=w-68,bh=h-483,n=faceKnobCount(model),s=faceSwitchCount(model);
        const auto a=geometry(bw,bh,model,s,n);const auto p=shell(model);
        assert((Rect{0,0,bw,bh}.contains(a.outer)));
        assert(std::abs(a.outer.w*p.sourceH-a.outer.h*p.sourceW)<p.sourceW);
        assert((Rect{0,0,p.sourceW,p.sourceH}.contains(p.face)));
        const auto f=registeredFace(a.outer,p);
        assert(f.x==a.plate.x&&f.y==a.plate.y&&f.w==a.plate.w&&f.h==a.plate.h);
        for(auto r:{a.top,a.middle,a.bottom})assert(a.outer.contains(r));
        assert(a.top.bottom()==a.middle.y&&a.middle.bottom()==a.bottom.y);
        assert(a.middle.contains(a.plate));
        for(auto r:{a.name,a.power,a.knobs,a.switches})assert(a.plate.contains(r));
        assert(!overlaps(a.knobs,a.power)&&!overlaps(a.switches,a.power)&&!overlaps(a.knobs,a.switches)&&!overlaps(a.name,a.knobs)&&!overlaps(a.name,a.power)&&!overlaps(a.name,a.switches));
        std::set<int> order;
        for(int i=0;i<n;++i){
            auto q=knobGeometry(a,model,n,i);
            assert(order.insert(visualKnobIndex(model,n,i)).second);
            assert(a.knobs.contains(q.label)&&a.knobs.contains(q.slider));
            assert(q.slider.w>0&&q.slider.h>0&&q.label.h>0);
            const auto drawable=q.inlineValue?std::min(q.slider.w-q.valueW,q.slider.h):std::min(q.slider.w,q.slider.h-q.valueH);
            assert(drawable==dialAreaH);
            assert(!overlaps(q.slider,q.label));
            for(int j=0;j<i;++j){auto prev=knobGeometry(a,model,n,j);assert(!overlaps(q.slider,prev.slider)&&!overlaps(q.label,prev.label)&&!overlaps(q.slider,prev.label)&&!overlaps(q.label,prev.slider));}
            if(i&&model!=Filmosound385){auto prev=knobGeometry(a,model,n,i-1);assert((q.inlineValue?inlinePitch:compactPitch)<76);}
            ++knobChecks;
        }
        for(int i=0;i<s;++i){
            auto r=switchCell(a.switches,s,i);assert(a.switches.contains(r)&&r.w==switchPitch&&r.h>=26);
            for(int j=0;j<i;++j)assert(!overlaps(r,switchCell(a.switches,s,j)));
            ++switchChecks;
        }
        ++cases;
    }
    assert(shell(TweedChamp).width<shell(Club).width&&shell(Club).width<shell(Major).width);
    assert(shell(Super).face.y*shell(Major).sourceH<shell(Major).face.y*shell(Super).sourceH);
    std::cout<<cases<<" registered amplifier model/viewport layouts, "<<knobChecks<<" identical 29px drawable knob areas, "<<switchChecks<<" disjoint live switch cells; bounds and aspect checks passed.\n";
}
