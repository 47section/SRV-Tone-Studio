#include "../DSP/RigEngine.h"
#include "../Source/LanePanelLayout.h"
#include <cassert>
#include <chrono>
#include <complex>
#include <cmath>
#include <iostream>
#include <numeric>

using namespace srv;
static double rms(const std::vector<float>& v,size_t from=0){
    double s=0;for(size_t i=from;i<v.size();++i){assert(std::isfinite(v[i])&&std::abs(v[i])<=1.01f);s+=v[i]*v[i];}
    return std::sqrt(s/double(v.size()-from));
}
static double delta(const std::vector<float>& a,const std::vector<float>& b){
    double d=0;for(size_t i=0;i<a.size();++i)d+=std::abs(a[i]-b[i]);return d/a.size();
}
static LaneSettings bbLane(){
    auto l=makeLane(7,6,6.5f,-8,0);
    l.circuit[bbMode]=1;l.circuit[bbNormalVolume]=6.5f;
    l.tone[master]=8;l.tone[reverb]=l.tone[tremolo]=l.tone[delay]=l.tone[rotary]=0;
    l.tone[pedal]=l.tone[boost]=l.tone[gate]=l.tone[compression]=0;
    l.tone[bass]=l.tone[mid]=l.tone[treble]=5;
    return l;
}
static std::vector<float> render(LaneSettings l,double fs,int block=127,float amp=.1f,double seconds=.35){
    Engine e;e.prepare(fs);EngineOptions o;o.bb=bbConfig(l.circuit,int(l.tone[ampModel]));o.fx=&l.fx;
    std::vector<float> a(size_t(fs*seconds));
    for(size_t i=0;i<a.size();++i)a[i]=amp*float(std::sin(2*srv::pi*143*i/fs)+.28*std::sin(2*srv::pi*2237*i/fs));
    for(int n=0;n<int(a.size());n+=block){float* p[]{a.data()+n};e.process(p,1,std::min(block,int(a.size())-n),l.tone,o);}
    rms(a);return a;
}
// Independent complex AC solve of the documented seven-node network.
static std::complex<double> expectedStack(double b,double m,double t,double hz,double fs){
    using Z=std::complex<double>;
    std::array<std::array<Z,7>,7> a{};std::array<Z,7> rhs{};
    auto stamp=[&](int i,int j,Z g){if(i>=0)a[i][i]+=g;if(j>=0)a[j][j]+=g;if(i>=0&&j>=0){a[i][j]-=g;a[j][i]-=g;}};
    auto r=[&](int i,int j,double ohms){stamp(i,j,1./std::max(1.,ohms));};
    const double omega=2*fs*std::tan(circuit::pi*hz/fs); // replaced below
    auto c=[&](int i,int j,double f){stamp(i,j,Z(0.,omega*f));};
    r(0,-1,600);rhs[0]=1./600;
    r(0,1,56e3);c(0,2,270e-12);c(1,3,.02e-6);c(1,5,.02e-6);
    r(2,6,(1-t)*250e3);r(6,3,t*250e3);r(3,4,circuit::audioTaper(b)*1e6);
    r(4,5,(1-m)*25e3);r(5,-1,m*25e3);r(6,-1,1e6);
    for(int k=0;k<7;++k){
        int pivot=k;for(int j=k+1;j<7;++j)if(std::abs(a[j][k])>std::abs(a[pivot][k]))pivot=j;
        std::swap(a[k],a[pivot]);std::swap(rhs[k],rhs[pivot]);
        const auto d=a[k][k];for(int j=k;j<7;++j)a[k][j]/=d;rhs[k]/=d;
        for(int i=0;i<7;++i)if(i!=k){auto x=a[i][k];for(int j=k;j<7;++j)a[i][j]-=x*a[k][j];rhs[i]-=x*rhs[k];}
    }
    return rhs[6];
}
static void testStack(){
    constexpr double fs=192000.;
    double maxError=0;
    for(auto settings:std::array<std::array<double,3>,3>{{{{.15,.2,.8}},{{.5,.5,.5}},{{.9,.8,.2}}}}){
        for(double hz:{50.,100.,500.,1200.,4000.}){
            bluesbreaker::ToneStack s;s.prepare(fs);s.configure(settings[0],settings[1],settings[2]);
            std::complex<double> response{},input{};
            const int period=int(fs/hz),warm=std::max(period*25,96000),count=period*10;
            for(int i=0;i<warm+count;++i){
                const double phi=2*circuit::pi*hz*i/fs;const double x=std::cos(phi),y=s.tick(x);
                if(i>=warm){const auto z=std::polar(1.,-phi);response+=z*y;input+=z*x;}
            }
            const auto actual=response/input;
            const auto reference=expectedStack(settings[0],settings[1],settings[2],hz,fs);
            const double error=std::abs(actual-reference);maxError=std::max(maxError,error);assert(error<1.e-5);
        }
    }
    std::cout<<"Seven-node tone stack vs independent complex AC solve: max absolute error "<<maxError<<"\n";
}
int main(){
    testStack();
    static_assert(bbMode==11&&eraAmp==17,"Append-only circuit indices");
    assert(circuitDefaults()[bbMode]==0&&specs[ampModel].max==7);
    const auto l=bbLane();assert(bbConfig(l.circuit,7).use&&!bbConfig(l.circuit,6).use);
    assert(std::abs(bbConfig(l.circuit,7).normalVolume-.65)<1e-6);
    auto z=l;z.circuit[bbJack]=1;assert(firstDeviceLoad(z.board,z.tone,&z.circuit)==136);
    z.circuit[bbJack]=4;assert(firstDeviceLoad(z.board,z.tone,&z.circuit)==500);
    auto base=render(l,48000);const auto level=rms(base,4000);
    std::cout<<"Bright high RMS "<<level<<"\n";assert(level>.005&&level<.8);
    assert(base==render(l,48000,511)); // settled controls: exact block invariance
    z=l;z.circuit[bbMode]=0;assert(delta(base,render(z,48000))>.001);
    z=l;z.tone[drive]=0;auto zero=render(z,48000);std::cout<<"Zero volume RMS "<<rms(zero,4000)<<"\n";assert(rms(zero,4000)<level*.02);
    z=l;z.circuit[bbJack]=1;const auto low=render(z,48000);std::cout<<"Low jack RMS "<<rms(low,4000)<<"\n";assert(rms(low,4000)<level);
    z=l;z.circuit[bbJack]=2;const auto normal=render(z,48000);assert(delta(base,normal)>.001);
    z.circuit[bbIntensity]=10;const auto trem=render(z,48000);assert(delta(normal,trem)>.001);
    z.circuit[bbJack]=0;assert(base==render(z,48000)); // tremolo not on bright input
    z=l;z.circuit[bbJack]=4;assert(delta(base,render(z,48000))>.001);
    for(auto p:{bass,mid,treble,presence,drive,master,sag,bias}){
        z=l;z.tone[p]=specs[p].min;auto lo=render(z,48000);
        z.tone[p]=specs[p].max;auto hi=render(z,48000);
        std::cout<<specs[p].name<<" min/max delta "<<delta(lo,hi)<<"\n";
        assert(delta(lo,hi)>.00005);
    }
    for(auto sr:{44100.,48000.,96000.,192000.}){
        for(int jack=0;jack<6;++jack){z=l;z.circuit[bbJack]=float(jack);z.circuit[bbIntensity]=10;
            z.tone[drive]=10;z.tone[bass]=10;z.tone[mid]=10;z.tone[treble]=10;z.tone[master]=10;
            assert(rms(render(z,sr,257,.8f,.08),size_t(sr*.04))>.0001);}
        std::cout<<"All six input routes stable at "<<sr<<" Hz\n";
    }
    // All four independent lanes using the new circuit, with stereo stems.
    RigSettings r=rigDefaults();r.main[rigMode]=1;r.main[mainLevel]=-6;
    for(int i=0;i<laneCount;++i){r.lanes[i]=l;r.lanes[i].mix[pan]=float(-75+i*50);r.lanes[i].circuit[bbJack]=float(i);}
    RigEngine rig;rig.prepare(48000);
    std::vector<float> x(48000),y(48000);
    for(size_t i=0;i<x.size();++i)x[i]=y[i]=.075f*std::sin(2*srv::pi*110*i/48000.);
    auto start=std::chrono::steady_clock::now();
    double worst=0;
    for(int i=0;i<int(x.size());i+=128){float* p[]{x.data()+i,y.data()+i};auto t=std::chrono::steady_clock::now();rig.process(p,2,std::min(128,int(x.size())-i),r);worst=std::max(worst,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count());}
    std::cout<<"Four lanes: "<<std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count()<<" s per 1s audio; worst block "<<worst<<"ms; RMS "<<rms(x,4000)<<"/"<<rms(y,4000)<<"\n";
    assert(rms(x,4000)>.0001&&rms(y,4000)>.0001);
    using namespace srvLanePanel;
    const Panel expected[]{Super,Vibro,Tweed,Dumbo,Major,Dumbo,Twin,Club,Generic,Dumbo,Bluesbreaker};
    for(int model=0;model<=srvAmp::Bluesbreaker;++model)assert(mapping(model).panel==expected[model]);
    for(int w=1200;w<=1600;w+=5){Rect a{0,0,(w-48)/4-25,42};auto f=fit(a,2048,256);assert(a.contains(f)&&f.w>=240&&f.h>=30&&f.w/f.h>=8);}
    std::cout<<"Bluesbreaker circuits, input loading, physical controls, four-lane processing and all 11 summary mappings passed.\n";
}
