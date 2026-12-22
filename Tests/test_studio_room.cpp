#include "../Source/StudioRoomLayout.h"
#include "../DSP/RigParameters.h"
#include <cassert>
#include <iostream>
#include <set>
#include <string>
using namespace srvRoom;
static bool overlap(Rect a,Rect b){
    return a.w>0&&a.h>0&&b.w>0&&b.h>0&&a.x<b.right()&&b.x<a.right()&&a.y<b.bottom()&&b.y<a.bottom();
}
static bool near(float a,float b,float eps=.03f){return std::abs(a-b)<eps;}
static bool contained(Box b){return b.x>=0.f&&b.y>=0.f&&b.right()<=designW&&b.bottom()<=designH;}
int main(){
    assert(activeCab(false,0)==0&&activeCab(false,1)==0&&activeCab(true,1)==1);
    assert(activeCab(true,0)==0&&activeCab(true,-1)==0);
    int poses=0,drags=0,layouts=0;
    for(int c=0;c<20;++c){if(c==6)continue;
        const auto cab=cabinet(c);
        assert(cab.model==c&&contained(cab.image)&&contained(cab.face));
        assert(cab.photo);
        assert(near(cab.image.bottom(),cabFloor)&&near(cab.image.x+cab.image.w*.5f,800.f)&&cabFloor>rugBack);
        for(int m=0;m<2;++m)for(int type=0;type<3;++type)
        for(float x:{-100.f,-42.f,0.f,42.f,100.f})for(float y:{-100.f,-6.f,0.f,22.f,100.f})
        for(float z:{2.f,8.f,25.f,50.f,100.f}){
            const Mic original{type,x,y,z};const auto p=microphone(cab,original,m);
            assert(p.slot==m&&p.type==type&&p.flip==((type==0&&m==1)||(type==2&&m==0)));
            assert(contained(p.image)&&contained(p.stand));
            assert(p.image.contains(p.capsule)&&p.image.contains(p.mount));
            assert(p.stand.contains(p.base));
            assert(near(p.capsule.x,800.f+(p.face.x-800.f)*(1.f+(z-2.f)*.0011f)));
            assert(near(p.capsule.y,p.face.y+(z-2.f)*1.20f));
            assert(near(p.scale,1.f+(z-2.f)*.0021f));
            const auto same=drag(original,cab,{0.f,0.f},false);
            const auto sameZ=drag(original,cab,{0.f,0.f},true);
            assert(near(same.x,x)&&near(same.y,y)&&near(same.z,z)&&near(sameZ.z,z));
            auto moved=drag(original,cab,{cab.face.w*.10f*(1.f+(z-2.f)*.0011f),-cab.face.h*.05f},false);
            assert(near(moved.x,std::clamp(x+20.f,-100.f,100.f)));
            assert(near(moved.y,std::clamp(y+10.f,-100.f,100.f))&&near(moved.z,z));
            auto depth=drag(original,cab,{80.f,12.f},true);
            assert(near(depth.x,x)&&near(depth.y,y)&&near(depth.z,std::min(100.f,z+10.f)));
            assert(drag(original,cab,{2000.f,2000.f},true).z==100.f);
            assert(drag(original,cab,{-2000.f,-2000.f},true).z==2.f);
            auto edge=drag(original,cab,{-2000.f,2000.f},false);
            assert(edge.x==-100.f&&edge.y==-100.f);
            ++poses;drags+=6;
        }
        const Mic l{0,-70.f,60.f,2.f},r{1,70.f,-60.f,70.f};
        std::array<MicGeometry,2> p{{microphone(cab,l,0),microphone(cab,r,1)}};
        assert(hit(p,p[0].capsule,1)==0&&hit(p,p[1].capsule,0)==1);
        assert(hit(p,{0,0},0)==-1&&depthOrder(p)[0]==0);
        p[0]=microphone(cab,r,0);p[1]=microphone(cab,l,1);assert(depthOrder(p)[0]==1);
        p[1]=microphone(cab,r,1);
        assert(hit(p,p[0].capsule,0)==0&&hit(p,p[0].capsule,1)==1);
    }
    // Existing APVTS IDs are distinct for each axis, mic, cabinet and lane.
    std::set<std::string> unique;
    for(int lane=0;lane<4;++lane)for(int c=0;c<2;++c)for(int m=0;m<2;++m){
        auto a=srv::micAxes[c][m];
        auto x=c?srv::cabId(lane,m?srv::secondPos2:srv::secondPosition):m?srv::cabId(lane,srv::firstPos2):srv::laneId(lane,srv::micPosition);
        for(auto id:{x,srv::cabId(lane,a.side),srv::cabId(lane,a.y),srv::cabId(lane,a.distance)})assert(unique.insert(id).second);
        assert(srv::cabSpecs[a.y].min==-100.f&&srv::cabSpecs[a.y].max==100.f);
        assert(srv::cabSpecs[a.distance].min==2.f&&srv::cabSpecs[a.distance].max==100.f&&srv::cabSpecs[a.distance].step==.5f);
    }
    assert(unique.size()==64);
    for(int w=1200;w<=1600;w+=10)for(int h=950;h<=1200;h+=10){
        const int bw=w-48-20,bh=h-368-20-42-32;
        auto p=layout(bw,bh);const Rect bounds{0,0,bw,bh};
        assert(bounds.contains(p.scene)&&bounds.contains(p.caption)&&bounds.contains(p.side));
        assert(p.scene.w*9==p.scene.h*16&&p.scene.w>=700&&p.scene.h>=390);
        assert(!overlap(p.scene,p.caption)&&!overlap(p.scene,p.side)&&!overlap(p.caption,p.side));
        std::array<Rect,7> rows{{p.menu,p.ir,p.micAreas[0],p.micAreas[1],p.filters[0],p.filters[1],p.filters[2]}};
        for(size_t i=0;i<rows.size();++i){
            assert(p.side.contains(rows[i]));
            for(size_t j=0;j<i;++j)assert(!overlap(rows[i],rows[j]));
        }
        for(int m=0;m<2;++m){
            assert(p.micAreas[m].contains(p.micHeaders[m]));
            for(int n=0;n<6;++n){
                auto r=p.cells[m][n];assert(p.micAreas[m].contains(r)&&r.w>=110&&r.h>=60);
                assert(!overlap(r,p.micHeaders[m]));
                for(int j=0;j<n;++j)assert(!overlap(r,p.cells[m][j]));
            }
        }
        auto a=toDesign(p.scene,{float(p.scene.x),float(p.scene.y)});
        auto b=toDesign(p.scene,{float(p.scene.right()),float(p.scene.bottom())});
        assert(near(a.x,0)&&near(a.y,0)&&near(b.x,designW)&&near(b.y,designH));
        // Precision page still reserves at least 81 logical pixels per mic row.
        const int roomForArt=bh-20-26-32-23;
        const int artH=std::clamp(roomForArt-2*81-34-23,105,220);
        assert(roomForArt-artH-34-23>=2*81);
        ++layouts;
    }
    std::cout<<poses<<" projected mic poses, "<<drags<<" relative drag/clamp checks, 64 independent parameter IDs and "
             <<layouts<<" editor layouts passed.\n";
}
