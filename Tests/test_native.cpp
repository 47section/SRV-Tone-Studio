#include "../Source/Native/NativeAudioRoute.h"
#include "../DSP/RigEngine.h"
#include <cassert>
#include <iostream>
#include <limits>
#include <memory>
#include <vector>

using namespace srvNative;
int main(){
    constexpr int n=8195;
    std::vector<float> guitar(n,.2f),left(n,99.f),right(n,99.f),extra(n,99.f);
    const float* input[]{nullptr,nullptr,guitar.data(),nullptr};
    float* outputs[]{nullptr,left.data(),nullptr,right.data(),nullptr};
    MonitorRoute route;
    auto mock=[](float* l,float* r,int len){for(int i=0;i<len;++i){r[i]=-l[i]*.5f;}};
    // No device yet: silence every valid physical output.
    assert(!route.render(input,4,outputs,5,n,mock));assert(left[10]==0&&right[n-1]==0);
    route.start(48000,true);assert(route.ready()&&!route.armed());
    // Muted at startup, including the real DSP callback (meters stay live).
    int processed=0;
    assert(route.render(input,4,outputs,5,n,[&](float* l,float* r,int count){assert(count<=maxBlock);processed+=count;mock(l,r,count);}));
    assert(processed==n&&left[0]==0&&right[n-1]==0);
    route.setMonitorDb(0);assert(route.arm());
    assert(route.render(input,4,outputs,5,n,mock));
    assert(left[0]>0&&left[0]<.01f&&std::abs(left[2000]-.2f)<1.e-6f&&std::abs(right[n-1]+.1f)<1.e-6f);
    route.setMonitorDb(-12);
    assert(route.render(input,4,outputs,5,n,mock));assert(std::abs(left[n-1]-.2f*monitorGain(-12))<1.e-6f);
    route.mute();assert(route.render(input,4,outputs,5,n,mock));assert(left[0]==0&&right[n-1]==0);
    // Re-open disables monitoring even if previously armed.
    assert(route.arm());route.stop();route.start(96000,true);assert(!route.armed());
    // Mono output folds stereo, not just left; select a sparse physical output.
    route.setMonitorDb(0);assert(route.arm());float* mono[]{nullptr,nullptr,extra.data()};
    assert(route.render(input,4,mono,3,n,mock));assert(std::abs(extra[n-1]-.05f)<1.e-6f);
    // A callback with extra live input or output channels is rejected, muted,
    // and stays locked out until the device lifecycle starts again.
    const float* badInputs[]{guitar.data(),guitar.data()};
    std::fill(left.begin(),left.end(),99);std::fill(right.begin(),right.end(),99);
    assert(!route.render(badInputs,2,outputs,5,n,mock));assert(route.fault()&&!route.arm()&&left[n-1]==0&&right[0]==0);
    route.start(44100,true);assert(route.arm());
    float* badOutputs[]{left.data(),right.data(),extra.data()};
    assert(!route.render(input,4,badOutputs,3,n,mock));assert(extra[0]==0&&route.fault());
    route.start(44100,true);assert(route.arm());
    assert(!route.render(nullptr,0,outputs,5,n,mock));assert(route.fault()&&left[0]==0);
    route.start(44100,true);assert(route.arm());assert(!route.render(input,4,nullptr,0,n,mock));assert(route.fault());
    // Non-finite input/output, extreme output values, and in-place driver
    // buffers never emit a NaN or out-of-range value at the hardware boundary.
    route.start(48000,true);assert(route.arm());
    guitar[100]=std::numeric_limits<float>::quiet_NaN();
    assert(route.render(input,4,outputs,5,n,[&](float* l,float* r,int count){
        for(int i=0;i<count;++i){assert(std::isfinite(l[i]));l[i]=99.f;r[i]=std::numeric_limits<float>::infinity();}
    }));
    assert(left[n-1]==1.f&&right[n-1]==0.f);
    std::fill(guitar.begin(),guitar.end(),.2f);
    float* alias[]{guitar.data(),right.data()};
    assert(route.render(input,4,alias,2,n,mock));assert(std::abs(guitar[n-1]-.2f)<1.e-6f);
    // All four internal lanes must remain audible in the master with stem-only
    // saved DAW routing when no external stem buffers have been supplied.
    // Compare real shared DSP output against the adapter (unity trim after ramp).
    for(float sr:{44100.f,48000.f,96000.f,192000.f}){
        auto a=std::make_unique<srv::RigEngine>(),b=std::make_unique<srv::RigEngine>();
        a->prepare(sr);b->prepare(sr);
        auto config=srv::consoleProgramSettings(49);config.main[srv::rigMode]=1;
        for(auto& lane:config.lanes){
            lane.mix[srv::enabled]=1;lane.mix[srv::mute]=lane.mix[srv::solo]=0;lane.mix[srv::level]=-12;
            lane.cabExtra[srv::laneRoute]=2;
        }
        auto refConfig=config;for(auto& lane:refConfig.lanes)lane.cabExtra[srv::laneRoute]=0;
        constexpr int k=4096;
        std::array<float,k> in{},al{},ar{},bl{},br{};
        route.start(sr,true);route.setMonitorDb(0);assert(route.arm());
        for(int pass=0;pass<3;++pass){
            for(int i=0;i<k;++i)in[i]=.08f*std::sin(2*srv::pi*110.f*float(i+pass*k)/sr);
            al=in;ar=in;float* ref[]{al.data(),ar.data()};
            a->process(ref,2,k,refConfig);
            const float* ins[]{in.data()};float* outs[]{bl.data(),br.data()};
            assert(route.render(ins,1,outs,2,k,[&](float* l,float* r,int count){
                std::copy_n(l,count,r);float* ptr[]{l,r};b->process(ptr,2,count,config);
            }));
            if(pass==2)for(int i=0;i<k;++i){
                assert(bl[i]==std::clamp(al[i],-1.f,1.f)&&br[i]==std::clamp(ar[i],-1.f,1.f));
            }
        }
        assert(*std::max_element(bl.begin(),bl.end())>1.e-5f);
    }
    for(int w:{800,1024,1280,1600,1920})for(int h:{560,720,960,1100}){
        const auto f=fitEditor(w,h);assert(f.scale>0&&f.x>=-1&&f.y>=-1);
        assert(f.x+1280*f.scale<=w+.01f&&f.y+960*f.scale<=h+.01f);
    }
    std::cout<<"Native route: startup/restart mute, sparse device channels, ramp/trim, fail-closed I/O, mono fold, oversized blocks, safe samples, four-chain fallback and DSP equality at four sample rates passed.\n";
}
