#include "Engine.h"
#include <cstdio>
#include <vector>
int main(){
 for(int rate:{44100,48000,96000})for(int j=0;j<32;++j){
  srv::Engine e;e.prepare(rate);std::vector<float> a(4096),b(4096);float* ptr[]{a.data(),b.data()};
  for(int i=0;i<4096;++i){float t=float(i)/rate;a[i]=.13f*std::sin(2*srv::pi*110*t)+.03f*std::sin(2*srv::pi*870*t);b[i]=a[i]*.8f;}
  e.process(ptr,2,4096,srv::presets()[size_t(j)].values);
  std::fwrite(a.data(),sizeof(float),a.size(),stdout);std::fwrite(b.data(),sizeof(float),b.size(),stdout);
 }
}
