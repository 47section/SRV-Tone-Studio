#include "RigEngine.h"
#include <chrono>
#include <ctime>
#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace srv;
// No timed allocation; report CPU time and wall-time tail separately.
int main(){
    constexpr int rate=48000,block=256,warm=100,blocks=750;
    for(int mode=0;mode<4;++mode){
        auto cfg=rigDefaults();cfg.main[rigMode]=1;cfg.performance[monoDI]=mode!=3;
        for(int l=0;l<laneCount;++l){
            cfg.lanes[l]=makeLane(mode==2?5:0,0,4,-14,0);
            cfg.lanes[l].circuit[ampCircuit]=mode!=2;
            cfg.lanes[l].circuit[sss002Mode]=mode==2;
            if(mode==1||mode==3){cfg.studio.ampDetail[l]=1;cfg.studio.tsDetail[l+1]=1;
                cfg.lanes[l].board[modularBoard]=1;cfg.lanes[l].board[ts9On]=1;cfg.studio.sends[l]={40,30};}
        }
        if(mode==1||mode==3){cfg.studio.pickup[pickupOn]=1;cfg.studio.aux[0][auxOn]=cfg.studio.aux[1][auxOn]=1;}
        RigEngine e;e.prepare(rate);std::array<float,block>x{},y{},signal{};float* p[]{x.data(),y.data()};
        for(int i=0;i<block;++i)signal[i]=.10f*std::sin(i*.063f)+.02f*std::sin(i*.316f);
        std::vector<double> times;times.reserve(blocks);double checksum=0;
        std::clock_t cpuStart=0;auto wallStart=std::chrono::steady_clock::now();
        for(int i=-warm;i<blocks;++i){
            x=signal;y=signal;
            if(i==0){cpuStart=std::clock();wallStart=std::chrono::steady_clock::now();}
            auto start=std::chrono::steady_clock::now();e.process(p,2,block,cfg);auto end=std::chrono::steady_clock::now();
            if(i>=0){times.push_back(std::chrono::duration<double,std::milli>(end-start).count());checksum+=x[i%block];}
        }
        double cpu=double(std::clock()-cpuStart)/CLOCKS_PER_SEC,wall=std::chrono::duration<double>(std::chrono::steady_clock::now()-wallStart).count();
        std::sort(times.begin(),times.end());const double duration=double(block*blocks)/rate,budget=1000.*block/rate;
        int late=int(times.end()-std::upper_bound(times.begin(),times.end(),budget));
        std::cout<<std::fixed<<std::setprecision(4)<<"mode="<<mode<<" cpu_s="<<cpu<<" cpu_pct="<<100.*cpu/duration<<" wall_s="<<wall
          <<" median_ms="<<times[blocks/2]<<" p95_ms="<<times[(blocks*95)/100]<<" max_ms="<<times.back()<<" late="<<late<<" checksum="<<checksum<<"\n";
    }
}
