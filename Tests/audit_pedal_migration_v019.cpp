#include "../DSP/RigEngine.h"
#include <iostream>
#include <cstring>
using namespace srv;
static bool match(const RigSettings& a,const RigSettings& b,float fs,int input,int block){
 RigEngine e,f;e.prepare(fs);f.prepare(fs);
 int n=int(fs*.18f);std::vector<float> x(n),y(n),u(n),v(n);
 for(int i=0;i<n;++i){float t=i/fs,s=input==0?0.f:input==1?(i==0?.4f:0.f):(.13f*std::sin(2*pi*110*t)+.03f*std::sin(2*pi*870*t))*std::exp(-4*t)*(input==2?.1f:input==3?1.f:3.f);x[i]=u[i]=s;y[i]=v[i]=s*.8f;}
 for(int i=0;i<n;i+=block){float* p[]{x.data()+i,y.data()+i};float* q[]{u.data()+i,v.data()+i};int len=std::min(block,n-i);e.process(p,2,len,a);f.process(q,2,len,b);}
 return !std::memcmp(x.data(),u.data(),n*sizeof(float))&&!std::memcmp(y.data(),v.data(),n*sizeof(float));
}
static void candidate(LaneSettings& l){auto old=l.board;migratePedalsToBoard(l);l.board[idleGateDb]=old[idleGateDb];if(l.tone[boost]>0){l.board[boostLevel]=std::clamp((l.board[boostOn]>.5f?l.board[boostLevel]:0.f)+l.tone[boost],0.f,18.f);l.board[boostOn]=1;}materializeBoard(l.board);}
int main(){for(int i=0;i<programCount();++i){auto a=originalConsoleProgramSettings(i);if(archivedProgram(i)||a.main[rigMode]<.5f)continue;
 for(int l=-1;l<laneCount;++l){auto b=a;if(l<0){if(a.main[frontOn]<.5f||a.frontBoard[modularBoard]>.5f)continue;LaneSettings tmp;tmp.tone=legacyGlobalTone(a);candidate(tmp);b.frontBoard=tmp.board;}else{if(a.lanes[l].mix[enabled]<.5f||a.lanes[l].board[modularBoard]>.5f)continue;candidate(b.lanes[l]);}
 auto ia=a,ib=b;if(l>=0){for(int j=0;j<laneCount;++j)if(j!=l)ia.lanes[j].mix[enabled]=ib.lanes[j].mix[enabled]=0;ia.lanes[l].mix[mute]=ib.lanes[l].mix[mute]=0;}
 bool ok=true;for(float fs:{44100.f,48000.f,96000.f,192000.f})for(int in=0;in<5;++in){if(!ok)break;for(int block:{127,512}){if(!match(a,b,fs,in,block)||!match(ia,ib,fs,in,block)){ok=false;break;}}}
 const bool expected=(i==75||i==76)&&l==0;
 std::cout<<i<<","<<l<<","<<(ok?"PASS":"RETAIN")<<","<<programName(i)<<std::endl;
 if(expected&&!ok)return 1;
 if(expected){const auto shipped=consoleProgramSettings(i);if(shipped.lanes[0].board!=b.lanes[0].board)return 2;}
 }
}}
