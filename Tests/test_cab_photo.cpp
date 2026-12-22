#include "../Source/CabPhotoLayout.h"
#include "../DSP/Parameters.h"
#include <cassert>
#include <iostream>
using namespace srvCabUi;
bool overlaps(Rect a,Rect b){
    return a.w>0&&a.h>0&&b.w>0&&b.h>0&&a.x<b.right()&&b.x<a.right()&&a.y<b.bottom()&&b.y<a.bottom();
}
int main(){
    constexpr std::array<Asset,7> cabs{{American410,American115,NoPhoto,American212,NoPhoto,Rotary110,NoPhoto}};
    for(int i=0;i<7;++i)assert(cabinetAsset(i)==cabs[i]);
    assert(cabinetAsset(-1)==NoPhoto&&cabinetAsset(7)==NoPhoto);
    assert(microphoneAsset(0)==DynamicMic&&microphoneAsset(1)==RibbonMic&&microphoneAsset(2)==NoPhoto);
    for(size_t i=0;i<photos.size();++i){
        const auto p=photos[i];
        assert(p.asset==int(i));
        assert((Rect{0,0,1152,864}.contains(p.crop)&&p.crop.w>0&&p.crop.h>0));
    }
    // Every cabinet combination including remembered Cab B selections and files.
    int states=0;
    for(int dual=0;dual<=1;++dual)for(int cab=0;cab<2;++cab)
      for(int full=0;full<=1;++full)for(int ir=0;ir<=1;++ir)
        for(int ready=0;ready<=1;++ready)for(int model=0;model<7;++model){
            const bool active=dual||cab==0;
            const bool wantCab=active&&!full&&!(ir&&ready)&&model!=6;
            const bool wantMics=active&&!full&&!ir&&model!=6;
            assert(enabled(dual,cab)==active);
            assert(cabinetPreview(dual,cab,full,ir,ready,model)==wantCab);
            assert(nativeEditable(dual,cab,full,ir,model)==wantMics);
            ++states;
        }
    int sizes=0;
    for(int w=1200;w<=1600;w+=10)for(int h=950;h<=1200;h+=10){
        const int groupW=(w-48-20)/2-7;
        const int rH=h-368-20-42-20-26-32-23;
        const int artW=groupW-20-4,artH=std::clamp(rH-2*81-34-23,105,220)-4;
        const auto a=layout(artW,artH);
        const std::array<Rect,3> areas{{a.cabinet,a.front,a.distance}};
        for(size_t i=0;i<areas.size();++i){
            assert((Rect{0,0,artW,artH}.contains(areas[i])));
            assert(areas[i].w>0&&areas[i].h>0);
            for(size_t j=0;j<i;++j)assert(!overlaps(areas[i],areas[j]));
        }
        assert(a.cabinet.w>=160&&a.cabinet.h>=64);
        assert(a.front.w>=150&&a.front.h>=95);
        assert(a.distance.w>=120&&a.distance.h>=95);
        assert(a.cabinet.h==artH-6);
        const Rect caption{a.front.x,artH+2,a.distance.right()-a.front.x,21};
        for(int m=0;m<2;++m){
            const int half=a.cabinet.w/2;
            const Rect button{a.cabinet.x+m*half+1,artH+3,half-2,21};
            assert(!overlaps(button,caption));
        }
        ++sizes;
    }
    std::cout<<"6 mapped images and all source crops, "<<states
             <<" cabinet/IR/NAM states, and "<<sizes<<" cabinet layout sizes passed.\n";
}
