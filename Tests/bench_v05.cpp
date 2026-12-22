#include "../DSP/RigEngine.h"
#include <chrono>
#include <iostream>
using namespace srv;
int main(){for(int sr:{48000,96000})for(int n:{1,3,4}){
  auto p=programSettings(43);
  for(int k=0;k<laneCount;++k){
    p.lanes[k]=p.lanes[0];p.lanes[k].mix[enabled]=k<n;p.lanes[k].mix[level]=-6;p.lanes[k].tone[drive]=7;p.lanes[k].circuit[ampCircuit]=1;
  }
#ifndef SRV_BENCH_STEREO
  p.performance[monoDI]=1;p.performance[autoHeadroom]=1;
#endif
  RigEngine e;e.prepare(sr);std::array<float,128> l{},r{}; float maxPeak=0; double total=0,worst=0;int blocks=sr/128;
  for(int b=0;b<blocks;++b){for(int i=0;i<128;++i)l[i]=r[i]=.15f*std::sin(6.283185307f*220*(b*128+i)/sr)+.06f*std::sin(6.283185307f*467*(b*128+i)/sr);float* a[]{l.data(),r.data()};auto st=std::chrono::steady_clock::now();e.process(a,2,128,p);double ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-st).count();total+=ms;worst=std::max(worst,ms);for(float x:l)maxPeak=std::max(maxPeak,std::abs(x));}
  std::cout<<sr<<" Hz "<<n<<" lanes stereo "<<total/(blocks*128.0/sr*1000)*100<<"% budget, max "<<maxPeak<<", worst "<<worst<<" ms"<<std::endl;
}}
