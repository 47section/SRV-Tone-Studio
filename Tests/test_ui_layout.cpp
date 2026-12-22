#include "../Source/EditorLayout.h"
#include <algorithm>
#include <cassert>
#include <iostream>
using namespace srvUi;
int main(){
    // The old Effects switch reached x=180 (outside the plate's x=168).
    constexpr auto plate=rackPlate(1100,153);
    static_assert(!plate.contains({30,28,150,25}));
    static_assert(plate.contains(rackPower));
    static_assert(plate.contains(rackTitle));
    int cases=0;
    // The editor supports 1200x950 through 1600x1200 logical pixels.
    // Verify all card counts and integral row sizes in the shared layout.
    for(int width=1200;width<=1600;width+=10)
      for(int height=950;height<=1200;height+=10)
        for(int count=1;count<=10;++count)
          for(bool fx:{false,true}){
            if(fx&&count>3) continue;
            const int cols=fx||count<=5?1:2,rows=(count+cols-1)/cols;
            const int bodyW=width-48-20,bodyH=height-368-20-49-18;
            const int rowH=std::min(fx?158:104,bodyH/rows);
            const auto p=rackPlate(bodyW/cols-6,rowH-5);
            assert(p.contains(rackTitle)&&p.contains(rackPower));
            assert(rackTitle.bottom()<=rackPower.y);
            // Control cells begin after the entire dark inset.
            assert(22+rackControlWidth>=p.right());
            // Ordering controls occupy the bottom 24 logical pixels.
            const Rect actions{22,rowH-5-5-24,116,24};
            assert(p.contains({actions.x+1,actions.y+1,actions.w-2,actions.h-2}));
            assert(rackPower.bottom()<=actions.y);
            ++cases;
          }
    for(int width:{1126,1526})for(int height:{107,172}){
        const auto p=rackPlate(width,height);
        assert(p.contains(rackPower)&&p.contains(rackTitle));
    }
    std::cout<<cases<<" rack layout cases passed: shared "<<rackPower.w<<"x"<<rackPower.h
             <<" power control is contained by the dark faceplate.\n";
}
