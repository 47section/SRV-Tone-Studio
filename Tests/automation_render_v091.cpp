// Compile with the v0.9.0 and v0.9.1 DSP include paths and compare raw outputs.
// Original #002 mode retained; no calibration or refined #002 selection in this regression.
#include "RigEngine.h"
#include <cstdio>
int main(){
    using namespace srv;
    for(int mode=0;mode<3;++mode){
        RigEngine e;e.prepare(48000);auto r=rigDefaults();r.main[rigMode]=mode==0?0:1;r.performance[monoDI]=mode==1;
        for(int l=0;l<4;++l){r.lanes[l]=makeLane(l==2?5:l==3?6:0,0,4,-14,0);r.lanes[l].circuit[ampCircuit]=1;r.lanes[l].circuit[sss002Mode]=l==2;}
        std::array<float,256>a{},b{};float* p[]{a.data(),b.data()};
        for(int k=0;k<128;++k){
            for(int i=0;i<256;++i){float t=float(i+k*256);a[i]=.1f*std::sin(t*.018f)+.035f*std::sin(t*.11f);b[i]=a[i]*.85f;}
            if(k%19==0)for(auto& l:r.lanes){l.tone[drive]=float(k%10);l.tone[treble]=float((k+3)%10);l.tone[tremolo]=k%2?65.f:0.f;l.tone[rotary]=k%2?22.f:0.f;l.tone[reverb]=float(k%80);}
            if(k%23==0){r.lanes[1].mix[mute]=k%2;r.lanes[3].mix[pan]=k%2?50:-50;}
            e.process(p,2,256,r);std::fwrite(a.data(),sizeof(float),a.size(),stdout);std::fwrite(b.data(),sizeof(float),b.size(),stdout);
        }
    }
}
