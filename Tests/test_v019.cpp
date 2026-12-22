#include "../DSP/RigEngine.h"
#include "../Source/StudioRoomLayout.h"
#include "../Source/PedalPhotoLayout.h"
#include "../Source/AmpPanelLayout.h"
#include <cassert>
#include <iostream>
int main(){
    int changed=0;
    for(int i=0;i<srv::programCount();++i){
        const auto a=srv::originalConsoleProgramSettings(i),b=srv::consoleProgramSettings(i);
        assert(a.main==b.main&&a.front==b.front&&a.frontBoard==b.frontBoard);
        for(int l=0;l<srv::laneCount;++l){
            assert(a.lanes[l].tone==b.lanes[l].tone&&a.lanes[l].mix==b.lanes[l].mix&&a.lanes[l].fx==b.lanes[l].fx&&a.lanes[l].circuit==b.lanes[l].circuit&&a.lanes[l].cabExtra==b.lanes[l].cabExtra);
            if(a.lanes[l].board!=b.lanes[l].board){assert((i==75||i==76)&&l==0&&b.lanes[l].board[srv::modularBoard]==1);++changed;}
        }
    }
    assert(changed==2&&srv::v0212ProgramCount()==132&&srv::programCount()==157&&srv::consoleProgramSettings(49).main[srv::rigMode]==1);
    for(int model=0;model<13;++model)for(int type=0;type<3;++type){
        const auto cab=srvRoom::cabinet(model);
        srvRoom::Mic a{type,-45.f,30.f,20.f},b{type,45.f,-30.f,50.f};
        std::array<srvRoom::MicGeometry,2> poses{{srvRoom::microphone(cab,a,0),srvRoom::microphone(cab,b,1)}};
        assert(srvRoom::hitDepth(poses,poses[0].base,1)==0&&srvRoom::hitDepth(poses,poses[1].base,0)==1);
        assert(srvRoom::hitDepth(poses,{0,0},0)==-1);
        auto same=poses;same[1].base=same[0].base;assert(srvRoom::hitDepth(same,same[0].base,1)==1);
        auto m=srvRoom::dragBaseDepth(a,29.6f);
        assert(m.x==a.x&&m.y==a.y&&m.type==a.type&&m.z==40.f);
        auto p=srvRoom::microphone(cab,m,0);assert(std::abs(p.base.y-poses[0].base.y-29.6f)<.001f);
        assert(srvRoom::dragBaseDepth(b,1000.f).z==100.f&&srvRoom::dragBaseDepth(b,-1000.f).z==2.f);
    }
    for(int w:{1132,1232,1532})for(int h:{490,500,740})for(int n=1;n<=12;++n){
        auto board=srvPedal::board(w,h,n);
        for(int i=0;i<n;++i){
            auto slot=srvPedal::slot(board,i);
            assert((srvUi::Rect{0,0,w,h}.contains(slot)));
            assert(board.area.y==(h-board.area.h)/2);
        }
    }
    for(int w:{1132,1232,1532})for(int h:{440,690})for(int i=0;i<srvAmp::Filmosound385;++i){
        auto g=srvAmp::geometry(w,h,i,srvAmp::faceSwitchCount(i));
        const auto p=srvAmp::shell(i);assert(g.outer.w>=p.width&&std::abs(g.outer.w*p.sourceH-g.outer.h*p.sourceW)<p.sourceW);
        assert(g.plate.h>=43&&g.outer.contains(g.plate));
    }
    std::cout<<"Factory compatibility, 2 verified pedal migrations, both stand-base depth handles, centered pedal rows and model-proportional amp heads passed.\n";
}
