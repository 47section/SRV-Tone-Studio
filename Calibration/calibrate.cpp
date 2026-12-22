// Matched DI/reference diagnostic. Three disjoint data subsets:
// training-only coordinate descent, validation-only model selection,
// final test used only after the selected candidate is frozen.
#include "../DSP/RigEngine.h"
#include <complex>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <limits>
#include <stdexcept>
using namespace srv;
constexpr size_t bands=8, total=bands, crest=bands+1, dynamics=bands+2;
struct Features{std::array<double,bands+3> db{};};
static double db(double energy){return 10*std::log10(std::max(1e-12,energy));}
static void fft(std::vector<std::complex<double>>& x){
    const size_t n=x.size();
    for(size_t i=1,j=0;i<n;++i){size_t bit=n>>1;for(;j&bit;bit>>=1)j^=bit;j^=bit;if(i<j)std::swap(x[i],x[j]);}
    for(size_t m=2;m<=n;m<<=1){
        const auto step=std::polar(1.,-2*circuit::pi/double(m));
        for(size_t i=0;i<n;i+=m){std::complex<double> w(1);for(size_t j=0;j<m/2;++j){
            auto a=x[i+j],b=w*x[i+j+m/2];x[i+j]=a+b;x[i+j+m/2]=a-b;w*=step;
        }}
    }
}
static std::vector<Features> features(const std::vector<float>& v,int fs){
    const int window=int(fs*.085),guard=std::min(128,window/8),n=window-guard;
    size_t nfft=1;while(nfft<size_t(n))nfft*=2;
    std::vector<Features> out;std::vector<std::complex<double>> spectrum(nfft);
    const double edges[]{40,100,200,400,800,1600,3200,6400,1e9};
    std::vector<double> hann(n);double norm=0;
    for(int i=0;i<n;++i){hann[i]=.5-.5*std::cos(2*circuit::pi*i/(n-1));norm+=hann[i]*hann[i];}
    for(size_t start=0;start+window<=v.size();start+=window){
        std::fill(spectrum.begin(),spectrum.end(),std::complex<double>{});Features f;double peak=0,sum=0,early=0,late=0;int ne=0,nl=0;
        for(int i=0;i<n;++i){double x=v[start+guard+i];spectrum[i]=x*hann[i];peak=std::max(peak,x*x);sum+=x*x;
            if(i<n/3){early+=x*x;++ne;}if(i>=2*n/3){late+=x*x;++nl;}
        }
        fft(spectrum);std::array<double,bands> energy{};
        for(size_t k=1;k<=nfft/2;++k){double hz=double(k)*fs/nfft;if(hz<edges[0]||hz>fs*.47)continue;
            auto j=size_t(std::upper_bound(edges,edges+bands+1,hz)-edges-1);
            if(j<bands)energy[j]+=2*std::norm(spectrum[k])/(norm*nfft);
        }
        for(size_t j=0;j<bands;++j)f.db[j]=db(energy[j]);
        f.db[total]=db(sum/n);f.db[crest]=db(peak)-f.db[total];f.db[dynamics]=db(early/ne)-db(late/nl);out.push_back(f);
    }return out;
}
struct Candidate{Values v;bool refined=false,bright=true,normal=false;};
static std::vector<float> render(const std::vector<float>& in,int sr,const Candidate& c){
    Engine e;e.prepare(sr);EngineOptions o;o.rawOutput=true;
    const int model=int(c.v[ampModel]);
    o.circuitAmp.use=model==0||model==1||model==6;o.circuitAmp.model=model;o.circuitAmp.refined=c.refined;
    o.circuitAmp.bright=c.bright;o.circuitAmp.normal=c.normal;
    if(model==5){o.sss.use=true;o.sss.high=3;o.sss.low=2;o.sss.refined=c.refined;}
    std::vector<float> v=in;v.resize(in.size()+Engine::latencySamples);
    for(size_t i=0;i<v.size();i+=256){float* p[]{v.data()+i};e.process(p,1,int(std::min<size_t>(256,v.size()-i)),c.v,o);}
    v.erase(v.begin(),v.begin()+Engine::latencySamples);v.resize(in.size());return v;
}
struct Score{double fit=0,validation=0,trim=0;};
static double trimFit(const std::vector<Features>& ref,const std::vector<Features>& got,size_t end){
    double trim=0;for(size_t i=0;i<end;++i)trim+=ref[i].db[total]-got[i].db[total];
    return std::clamp(trim/double(end),-24.,24.);
}
static double error(const std::vector<Features>& ref,const std::vector<Features>& got,size_t start,size_t end,double trim,int fs){
    const double lower[]{40,100,200,400,800,1600,3200,6400};double x=0,weight=0;
    for(size_t i=start;i<end;++i)for(size_t j=0;j<bands+3;++j){
        if(j<bands&&lower[j]>=fs*.47)continue;
        const double w=j==total?2.:j>=bands+1?.65:std::clamp((ref[i].db[j]-ref[i].db[total]+55)/40.,.05,1.);
        const double d=got[i].db[j]+(j<=total?trim:0)-ref[i].db[j];x+=w*d*d;weight+=w;
    }return std::sqrt(x/weight);
}
int main(int argc,char** argv){
    try{
        if(argc!=5){std::cerr<<"usage: srv_calibrate PAIRS.txt SAMPLE_RATE AMP_INDEX CAB_INDEX\n";return 2;}
        int sr=std::stoi(argv[2]),amp=std::stoi(argv[3]),cab=std::stoi(argv[4]);if(sr<8000||sr>192000||amp<0||amp>7||cab<0||cab>6)throw std::runtime_error("invalid rate or model");
        std::ifstream f(argv[1]);if(!f)throw std::runtime_error("cannot open pairs");std::vector<float> x,y;float a,b;
        while(f>>a>>b){if(!std::isfinite(a)||!std::isfinite(b)||std::abs(a)>8||std::abs(b)>32)throw std::runtime_error("invalid samples");x.push_back(a);y.push_back(b);if(x.size()>=size_t(sr)*8)break;}
        if(x.size()<size_t(int(sr*.085))*9)throw std::runtime_error("need at least nine complete 85ms windows");
        auto rms=[](const std::vector<float>& a){double z=0;for(float x:a)z+=double(x)*x;return std::sqrt(z/a.size());};
        if(rms(x)<1e-5||rms(y)<1e-5)throw std::runtime_error("silent DI/reference");
        const auto ref=features(y,sr);const size_t train=ref.size()/3,valid=2*ref.size()/3;
        Candidate c{defaults()};
        c.v[ampModel]=float(amp);c.v[cabModel]=float(cab);c.v[input]=c.v[output]=0;
        c.v[drive]=4;c.v[master]=6;c.v[bass]=c.v[mid]=c.v[treble]=c.v[presence]=5;
        c.v[gate]=c.v[compression]=c.v[pedal]=c.v[octave]=c.v[boost]=c.v[wahMode]=c.v[blend]=0;
        c.v[delay]=c.v[reverb]=c.v[tremolo]=c.v[rotary]=0;
        auto getFeatures=[&](const Candidate& q){return features(render(x,sr,q),sr);};
        int trials=0;
        auto evaluate=[&](const Candidate& q){++trials;auto got=getFeatures(q);auto trim=trimFit(ref,got,train);return Score{error(ref,got,0,train,trim,sr),error(ref,got,train,valid,trim,sr),trim};};
        const auto initial=c;auto base=evaluate(c),best=base,selectedScore=base;Candidate selected=c;
        for(double step:{1.5,.75}){
            for(auto p:{drive,master,bass,mid,treble,presence,input,micPosition}){
                if(p==micPosition&&cab==6)continue;auto center=c;
                for(double sign:{-1.,1.}){auto q=center;double delta=p==input?step*2:p==micPosition?step*12:step;
                    q.v[p]=std::clamp(float(center.v[p]+sign*delta),specs[p].min,specs[p].max);
                    auto s=evaluate(q);if(s.fit<best.fit){c=q;best=s;}}
            }
            if(amp==0||amp==1||amp==6||amp==5){
                auto q=c;q.refined=!c.refined;auto s=evaluate(q);if(s.fit<best.fit){c=q;best=s;}
                if(amp!=5){q=c;q.bright=!c.bright;s=evaluate(q);if(s.fit<best.fit){c=q;best=s;}q=c;q.normal=!c.normal;s=evaluate(q);if(s.fit<best.fit){c=q;best=s;}}
            }
            if(best.validation<selectedScore.validation){selected=c;selectedScore=best;}
        }
        // Test-set errors are computed only after selection, never fed back.
        const auto baselineFeatures=getFeatures(initial),selectedFeatures=getFeatures(selected);
        const double baseTest=error(ref,baselineFeatures,valid,ref.size(),base.trim,sr),test=error(ref,selectedFeatures,valid,ref.size(),selectedScore.trim,sr);
        std::cout<<std::fixed<<std::setprecision(3);
        std::cout<<"Matched DI/reference | "<<sr<<" Hz | "<<x.size()<<" samples | "<<ref.size()<<" windows | "<<trials<<" training trials\n";
        std::cout<<"Native amp "<<amp<<" cabinet "<<cab<<" | engine latency compensated "<<Engine::latencySamples<<" samples\n";
        std::cout<<"Train/validation/final test: "<<train<<"/"<<valid-train<<"/"<<ref.size()-valid<<" windows. Weighted FFT band, RMS, crest & envelope error (dB; lower is better)\n";
        std::cout<<"Baseline train "<<base.fit<<" validation "<<base.validation<<" test "<<baseTest<<" gain trim "<<base.trim<<" dB\n";
        std::cout<<"Selected train "<<selectedScore.fit<<" validation "<<selectedScore.validation<<" test "<<test<<" gain trim "<<selectedScore.trim<<" dB\n";
        for(auto p:{drive,master,bass,mid,treble,presence,input,micPosition})std::cout<<specs[p].name<<": "<<selected.v[p]<<" (baseline "<<initial.v[p]<<")\n";
        std::cout<<"Refined circuit: "<<(selected.refined?"On":"Off")<<"\nBright: "<<(selected.bright?"On":"Off")<<"\nNormal channel: "<<(selected.normal?"On":"Off")<<"\n";
        std::cout<<"Reference gain trim "<<selectedScore.trim<<" dB; apply with output/fader, check headroom.\n";
        std::cout<<"Final test "<<(test<baseTest?"improved":"did not improve")<<"; synthetic/paired reference match is not waveform-level, listening, or historical song verification.\n";
    }catch(const std::exception& e){std::cerr<<"Calibration error: "<<e.what()<<"\n";return 1;}
}
