#include "../DSP/RigEngine.h"
#include <cassert>
#include <complex>
#include <iostream>
using namespace srv;
using C=std::complex<double>;
// Independent frequency-domain nodal calculation for the provisional High/Low
// filter network, including the bilinear frequency mapping of the trapezoidal
// companion solver. This checks the software implementation, not original hardware.
static C ac(double fs,double hz,int high,int low,bool refined){
    std::array<std::array<C,9>,8> a{};
    C s(0,2*fs*std::tan(circuit::pi*hz/fs));
    auto stamp=[&](int i,int j,C g){a[i][i]+=g;if(j>=0){a[j][j]+=g;a[i][j]-=g;a[j][i]-=g;}};
    auto R=[&](int i,int j,double r){stamp(i,j,1./r);};
    auto cap=[&](int i,int j,double c){stamp(i,j,s*c);};
    R(0,-1,38000);a[0][8]=1./38000;
    cap(0,1,10e-9);stamp(1,2,1./(s*.3));R(2,3,500);
    cap(0,4,1e-9);R(3,4,470e3);cap(4,-1,2e-9);
    if(refined)R(4,6,820e3);
    cap(4,6,sss002::highCaps[high]);
    double above=1,below=1;for(int k=0;k<6;++k)(k<low?above:below)+=sss002::lowSteps[k];
    R(3,5,above);R(5,7,below);R(7,-1,12e3);cap(3,7,10e-9);R(5,6,270e3);R(6,-1,100e3);
    for(int i=0;i<8;++i){int p=i;for(int j=i+1;j<8;++j)if(std::abs(a[j][i])>std::abs(a[p][i]))p=j;std::swap(a[i],a[p]);auto d=a[i][i];assert(std::abs(d)>1e-14);
        for(int j=i;j<9;++j)a[i][j]/=d;
        for(int k=0;k<8;++k)if(k!=i){auto m=a[k][i];for(int j=i;j<9;++j)a[k][j]-=m*a[i][j];}}
    return a[6][8];
}
int main(){
    Ring r;r.prepare(137);for(int i=0;i<12345;++i){
        float delay=1.f+float((i*37)%133)+.37f;size_t n=r.v.size(),whole=size_t(delay),p=(r.pos+n-whole)%n,j=(p+n-1)%n;
        assert(r.read(delay)==mix(r.v[p],r.v[j],delay-float(whole)));r.write(std::sin(i*.015f));
    }
    // Same coefficient creation and accumulation order as v0.9.0.
    Oversampler os;os.prepare();std::array<float,17> lo{};std::array<float,65> hi{};int ip=0,hp=0;
    for(int i=0;i<12345;++i){
        float x=std::sin(i*.07f)*.4f;lo[ip]=x;float expected=0;
        auto fn=[](float v){return std::tanh(v*2.f+.03f);};
        for(int phase=0;phase<4;++phase){float up=0;int j=ip;for(int k=phase;k<65;k+=4){up+=os.h[k]*lo[j];if(--j<0)j=16;}
            hi[hp]=fn(up*4);if(phase==0){int z=hp;for(int k=0;k<65;++k){expected+=os.h[k]*hi[z];if(--z<0)z=64;}}
            if(++hp==65)hp=0;}
        if(++ip==17)ip=0;
        assert(os.process(x,fn)==expected);
    }
    double maxError=0,largestDifference=0;
    for(int fs:{44100,48000,96000,192000})for(int high=0;high<7;++high)for(int low=0;low<7;++low){
        sss002::FilterNetwork filter;
        for(bool refined:{false,true}){
            filter.prepare();filter.configure(fs,high,low,refined);
            for(double hz:{400.,3200.}){
                C result{};int warm=fs/10,n=fs/20;
                for(int i=0;i<warm+n;++i){double phase=2*circuit::pi*hz*i/fs;
                    double y=filter.tick(std::cos(phase));assert(std::isfinite(y));
                    if(i>=warm)result+=y*std::polar(2./n,-phase);}
                double err=std::abs(result-ac(fs,hz,high,low,refined));maxError=std::max(maxError,err);
                assert(err<.002);
                largestDifference=std::max(largestDifference,std::abs(ac(fs,hz,high,low,true)-ac(fs,hz,high,low,false)));
            }
        }
        filter.configure(fs,high,low,false);for(int i=0;i<512;++i)assert(std::isfinite(filter.tick(i==0?1:0)));
    }
    assert(largestDifference>.001);
    std::cout<<"Ring and FIR exact samples; 392 configurations x 2 frequencies, max complex response error "<<maxError<<"; max topology difference "<<largestDifference<<"\n";
    assert(historicalProgramCount()==75&&srvProgramCount()==77);
    for(int i=0;i<calibratedCount;++i){
        auto preset=programSettings(historicalProgramCount()+i);auto& l=preset.lanes[0];
        assert(l.circuit[ampCircuit]==1&&preset.studio.ampDetail[0]==1&&l.tone[cabModel]==(i?6:0));
        assert(l.mix[enabled]==1&&preset.main[frontOn]==0&&preset.main[mainLevel]==0);
        for(int j=1;j<4;++j)assert(preset.lanes[j].mix[enabled]==0);
        assert(stableProgramId(historicalProgramCount()+i)==76+i);
        RigEngine rig;rig.prepare(48000);Engine native;native.prepare(48000);
        EngineOptions opt;opt.rawOutput=true;opt.circuitAmp=ampConfig(l.circuit,0);opt.circuitAmp.refined=true;
        std::vector<float> x(4096),a(4096),b(4096);float* p[]{a.data(),b.data()};float* direct[]{x.data()};
        for(int j=0;j<4096;++j)x[j]=a[j]=b[j]=.1f*std::sin(j*.037f)+.02f*std::sin(j*.11f);
        native.process(direct,1,4096,l.tone,opt);rig.process(p,2,4096,preset);
        double e=0,energy=0;for(size_t j=512;j<a.size();++j){float target=limiter(x[j-Engine::latencySamples]*gain(l.mix[level]));e+=(a[j]-target)*(a[j]-target);energy+=target*target;}
        assert(energy>1e-8&&e/energy<1e-4);
    }
    // Exercise all four refined native #002 lanes and ensure finite output.
    auto cfg=rigDefaults();cfg.performance[monoDI]=1;for(int l=0;l<4;++l){cfg.lanes[l]=makeLane(5,0,5,-14,0);cfg.lanes[l].circuit[sss002Mode]=1;cfg.studio.ampDetail[l]=1;}
    for(int fs:{44100,48000,96000,192000}){RigEngine engine;engine.prepare(fs);std::array<float,512>a{},b{};float* p[]{a.data(),b.data()};float peak=0;
        for(int block=0;block<16;++block){for(int i=0;i<512;++i)a[i]=b[i]=.1f*std::sin(i*.037f+block);engine.process(p,2,512,cfg);
            for(float x:a){assert(std::isfinite(x)&&std::abs(x)<=1);peak=std::max(peak,std::abs(x));}}
        assert(peak>1e-5f);
    }
}
