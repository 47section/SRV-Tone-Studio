#pragma once
#include "ExternalModels.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <complex>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <vector>
#include <string>
#include <cstdint>
namespace srv::external {
// Single audio reader, serialized writers. Never destroy a backend on the
// audio thread. The reader protects a snapshot before dereferencing it.
template<class T> class Slot {
    std::atomic<T*> current{nullptr},hazard{nullptr};
    std::mutex writer;
    std::unique_ptr<T> owner;
    std::vector<std::unique_ptr<T>> retired;
public:
    void publish(std::unique_ptr<T> next){
        std::lock_guard<std::mutex> lock(writer);
        if(owner)retired.reserve(retired.size()+1);
        current.store(next.get());
        if(owner)retired.push_back(std::move(owner));owner=std::move(next);
        auto h=hazard.load();retired.erase(std::remove_if(retired.begin(),retired.end(),[&](const auto& p){return p.get()!=h;}),retired.end());
    }
    T* acquire() noexcept {
        T* p=nullptr;
        do {p=current.load();hazard.store(p);}while(p!=current.load());
        return p;
    }
    void release() noexcept {hazard.store(nullptr);}
    bool loaded() const noexcept{return current.load()!=nullptr;}
};
inline constexpr float pi=3.14159265358979323846f;
inline float finite(float x) noexcept {return std::isfinite(x)?std::clamp(x,-32.f,32.f):0.f;}
inline float sigmoid(float x) noexcept{return 1.f/(1.f+std::exp(-std::clamp(x,-30.f,30.f)));}
struct WeightReader {
    const std::vector<float>& weights;size_t pos=0;
    float one(){if(pos>=weights.size())throw std::runtime_error("NAM weight count too small");float x=weights[pos++];if(!std::isfinite(x)||std::abs(x)>10000)throw std::runtime_error("Invalid NAM weight");return x;}
    std::vector<float> take(size_t n){if(n>weights.size()-pos)throw std::runtime_error("NAM weight count mismatch");std::vector<float> a(n);for(float& v:a)v=one();return a;}
    void finish(){if(pos!=weights.size())throw std::runtime_error("Unsupported NAM weight layout");}
};
class NeuralModel {
public:
    virtual ~NeuralModel()=default;
    virtual float tick(float) noexcept=0;
};
struct Dense {
    int in=0,out=0;std::vector<float> w,b;
    Dense()=default;
    Dense(int ni,int no,bool bias,WeightReader& r):in(ni),out(no),w(r.take(size_t(ni)*no)),b(bias?r.take(size_t(no)):std::vector<float>(size_t(no),0.f)){}
    void apply(const float* x,float* y)const noexcept {
        for(int o=0;o<out;++o){float q=b[size_t(o)];const float* row=w.data()+size_t(o)*in;
            for(int i=0;i<in;++i)q+=row[i]*x[i];y[o]=q;}
    }
};
struct WaveSpec {int input=1,channels=0,head=0,kernel=3;bool gated=false,headBias=false;std::vector<int> dilation;std::vector<int> kernels;std::vector<float> slopes;int headKernel=1;};
class WaveNet final:public NeuralModel{
    struct Layer{
        int n=0,k=0,d=0,outputs=0;bool gated=false;float slope=-1;
        std::vector<float> w,b,condition,history,a,residual;
        Dense projection;
        size_t frame=0,frames=0;
        Layer(const WaveSpec& spec,size_t i,WeightReader& r):n(spec.channels),k(spec.kernels.empty()?spec.kernel:spec.kernels[i]),d(spec.dilation[i]),outputs(n*(spec.gated?2:1)),gated(spec.gated),slope(spec.slopes.empty()?-1.f:spec.slopes[i]),
            w(size_t(outputs)*n*k),b(),condition(),a(size_t(outputs)),residual(size_t(n)){
            // File convolution is [output][input][kernel] (oldest first).
            // Reorder to [kernel][output][input] for contiguous SIMD-friendly dots.
            for(int o=0;o<outputs;++o)for(int i=0;i<n;++i)for(int j=0;j<k;++j)w[(size_t(j)*outputs+o)*n+i]=r.one();
            b=r.take(size_t(outputs));condition=r.take(size_t(outputs));
            projection=Dense(n,n,true,r);frames=size_t(k-1)*size_t(d)+1;history.assign(frames*size_t(n),0);
        }
        void process(float conditionInput,float* x,float* head) noexcept{
            std::copy_n(x,n,history.data()+frame*n);
            for(int o=0;o<outputs;++o)a[o]=b[o]+condition[o]*conditionInput;
            for(int j=0;j<k;++j){
                const size_t offset=size_t(k-1-j)*d,idx=frame>=offset?frame-offset:frame+frames-offset;
                const float* past=history.data()+idx*n;
                for(int o=0;o<outputs;++o){const float* row=w.data()+(size_t(j)*outputs+o)*n;float q=0;for(int i=0;i<n;++i)q+=row[i]*past[i];a[o]+=q;}
            }
            if(++frame==frames)frame=0;
            for(int i=0;i<n;++i){a[i]=(slope<0?std::tanh(a[i]):a[i]>=0?a[i]:slope*a[i])*(gated?sigmoid(a[i+n]):1.f);head[i]+=a[i];}
            projection.apply(a.data(),residual.data());for(int i=0;i<n;++i)x[i]+=residual[i];
        }
    };
    // Causal head convolution; coefficients are serialized [out,in,kernel].
    struct Head {
        int in=0,out=0,k=1;size_t frame=0;
        std::vector<float> w,b,history;
        Head(int ni,int no,int kernel,bool bias,WeightReader& r):in(ni),out(no),k(kernel),w(size_t(ni)*no*kernel),b(),history(size_t(ni)*kernel,0){
            for(int o=0;o<out;++o)for(int i=0;i<in;++i)for(int j=0;j<k;++j)w[(size_t(j)*out+o)*in+i]=r.one();
            b=bias?r.take(size_t(no)):std::vector<float>(size_t(no),0);
        }
        void apply(const float* x,float* y)noexcept{
            std::copy_n(x,in,history.data()+frame*in);
            for(int o=0;o<out;++o)y[o]=b[o];
            for(int j=0;j<k;++j){size_t offset=size_t(k-1-j),idx=(frame+size_t(k)-offset)%size_t(k);
                const float* a=history.data()+idx*in;
                for(int o=0;o<out;++o){const float* row=w.data()+(size_t(j)*out+o)*in;for(int i=0;i<in;++i)y[o]+=row[i]*a[i];}
            }
            if(++frame==size_t(k))frame=0;
        }
    };
    struct Stage {
        int n=0,headN=0;Dense input;std::unique_ptr<Head> headOut;
        std::vector<Layer> layers;
        std::vector<float> x,head,h;
        Stage(const WaveSpec& s,WeightReader& r):n(s.channels),headN(s.head),input(s.input,n,false,r),x(size_t(n)),head(size_t(n)),h(size_t(headN)){
            for(size_t i=0;i<s.dilation.size();++i)layers.emplace_back(s,i,r);
            headOut=std::make_unique<Head>(n,headN,s.headKernel,s.headBias,r);
        }
        void process(float cond,const float* previous,const float* priorHead) noexcept {
            input.apply(previous,x.data());
            if(priorHead)std::copy_n(priorHead,n,head.data());else std::fill(head.begin(),head.end(),0.f);
            for(auto& l:layers)l.process(cond,x.data(),head.data());
            headOut->apply(head.data(),h.data());
        }
    };
    std::vector<Stage> stages;float scale=1;
public:
    WaveNet(const std::vector<WaveSpec>& spec,const std::vector<float>& w){
        if(spec.empty()||spec.size()>4)throw std::runtime_error("Unsupported WaveNet stack count");
        WeightReader r{w};int lastIn=1,lastHead=0;size_t receptive=1,historyFloats=0;
        for(const auto& s:spec){
            if(s.input!=lastIn||s.channels<1||s.channels>64||s.head<1||s.head>64||s.kernel<1||s.kernel>64||s.dilation.empty()||s.dilation.size()>64||(lastHead&&lastHead!=s.channels))throw std::runtime_error("Unsupported classic WaveNet dimensions");
            if((!s.kernels.empty()&&s.kernels.size()!=s.dilation.size())||(!s.slopes.empty()&&s.slopes.size()!=s.dilation.size())||s.headKernel<1||s.headKernel>64)throw std::runtime_error("Unsupported WaveNet kernel/activation list");
            for(size_t i=0;i<s.dilation.size();++i){int d=s.dilation[i],k=s.kernels.empty()?s.kernel:s.kernels[i];if(d<1||d>16384||k<1||k>64)throw std::runtime_error("Unsupported WaveNet dilation/kernel");receptive+=size_t(k-1)*d;historyFloats+=(size_t(k-1)*d+1)*s.channels;}
            receptive+=size_t(s.headKernel-1);historyFloats+=size_t(s.headKernel)*s.channels;
            if(historyFloats>4000000||receptive>100000)throw std::runtime_error("WaveNet history too large");
            stages.emplace_back(s,r);lastIn=s.channels;lastHead=s.head;
        }
        if(lastHead!=1)throw std::runtime_error("Only mono WaveNet captures supported");
        scale=r.one();r.finish();
        for(size_t i=0;i<receptive;++i)(void)tick(0.f);
    }
    float tick(float in) noexcept override {
        const float* previous=&in;const float* head=nullptr;
        for(auto& s:stages){s.process(in,previous,head);previous=s.x.data();head=s.h.data();}
        return finite(*head*scale);
    }
};
class LSTM final:public NeuralModel{
    struct Cell{
        int in=0,n=0;Dense gates;std::vector<float> inputHidden,c,g;
        Cell(int input,int hidden,WeightReader& r):in(input),n(hidden),gates(input+hidden,4*hidden,true,r),
            inputHidden(size_t(input+hidden),0.f),c(),g(size_t(4*hidden)){
            auto h=r.take(size_t(n));std::copy(h.begin(),h.end(),inputHidden.begin()+in);c=r.take(size_t(n));
        }
        const float* tick(const float* x)noexcept{
            std::copy_n(x,in,inputHidden.data());gates.apply(inputHidden.data(),g.data());
            for(int i=0;i<n;++i){c[i]=sigmoid(g[n+i])*c[i]+sigmoid(g[i])*std::tanh(g[2*n+i]);inputHidden[in+i]=sigmoid(g[3*n+i])*std::tanh(c[i]);}
            return inputHidden.data()+in;
        }
    };
    std::vector<Cell> cells;Dense head;
public:
    LSTM(int layers,int hidden,const std::vector<float>& w){
        if(layers<1||layers>4||hidden<1||hidden>64)throw std::runtime_error("Unsupported LSTM dimensions");
        WeightReader r{w};for(int i=0;i<layers;++i)cells.emplace_back(i?hidden:1,hidden,r);
        head=Dense(hidden,1,true,r);r.finish();
        for(int i=0;i<4096;++i)(void)tick(0.f);
    }
    float tick(float in) noexcept override {const float* p=&in;for(auto& c:cells)p=c.tick(p);float out=0;head.apply(p,&out);return finite(out);}
};
class Capture final:public ExternalAmp{
    std::array<std::unique_ptr<NeuralModel>,2> model;bool full=false;
public:
    Capture(std::unique_ptr<NeuralModel> a,std::unique_ptr<NeuralModel> b,bool cab=false):model{std::move(a),std::move(b)},full(cab){}
    bool includesCabinet()const noexcept override{return full;}
    float tick(float x,int ch) noexcept override{return model[size_t(ch)]->tick(x);}
};
// Zero additional processing latency: direct 128-tap head plus partitioned
// FFT tail, offset by exactly one 128-sample block. At the end of block N
// the convolution of input N with the first tail kernel is ready for N+1.
class PartitionedIR {
    static constexpr size_t B=128,N=2*B;
    using C=std::complex<float>;using Spectrum=std::array<C,N>;
    std::array<C,N/2> roots{};std::array<size_t,N> rev{};
    std::array<float,B> head{},history{},inBlock{},tail{},overlap{};
    Spectrum temp{},sum{};
    std::vector<Spectrum> kernel,inputHistory;
    size_t pos=0,write=0,parts=0;
    void fft(Spectrum& x,bool inverse)const noexcept{
        for(size_t i=0;i<N;++i)if(i<rev[i])std::swap(x[i],x[rev[i]]);
        for(size_t len=2;len<=N;len*=2)for(size_t j=0;j<N;j+=len)for(size_t k=0;k<len/2;++k){
            C w=roots[k*(N/len)];if(inverse)w=std::conj(w);
            C a=x[j+k],b=x[j+k+len/2]*w;x[j+k]=a+b;x[j+k+len/2]=a-b;
        }
        if(inverse)for(auto& v:x)v/=float(N);
    }
public:
    explicit PartitionedIR(const std::vector<float>& h){
        if(h.empty()||h.size()>65536)throw std::runtime_error("IR must contain 1 to 65536 samples after resampling");
        for(size_t i=0;i<N/2;++i)roots[i]=std::polar(1.f,-2*pi*float(i)/float(N));
        for(size_t i=0;i<N;++i){size_t r=0,v=i;for(size_t k=1;k<N;k*=2){r=(r<<1)|(v&1);v>>=1;}rev[i]=r;}
        for(size_t i=0;i<std::min(B,h.size());++i)head[i]=h[i];
        parts=h.size()>B?(h.size()-B+B-1)/B:0;kernel.resize(parts);inputHistory.resize(parts);
        for(size_t p=0;p<parts;++p){auto& k=kernel[p];k.fill(C{});for(size_t i=0;i<B&&B+p*B+i<h.size();++i)k[i]=h[B+p*B+i];fft(k,false);inputHistory[p].fill(C{});}
    }
    float tick(float x)noexcept{
        history[pos]=inBlock[pos]=x;float y=tail[pos];
        // Split ring dot avoids modulo in the inner loop.
        for(size_t i=0;i<=pos;++i)y+=head[i]*history[pos-i];
        for(size_t i=pos+1;i<B;++i)y+=head[i]*history[B+pos-i];
        if(++pos==B){
            pos=0;
            if(parts){
                temp.fill(C{});for(size_t i=0;i<B;++i)temp[i]=inBlock[i];fft(temp,false);inputHistory[write]=temp;
                sum.fill(C{});for(size_t p=0;p<parts;++p){size_t j=write>=p?write-p:write+parts-p;const auto& xspec=inputHistory[j];const auto& k=kernel[p];for(size_t i=0;i<N;++i)sum[i]+=xspec[i]*k[i];}
                fft(sum,true);for(size_t i=0;i<B;++i){tail[i]=sum[i].real()+overlap[i];overlap[i]=sum[B+i].real();}
                if(++write==parts)write=0;
            }
        }return finite(y);
    }
};
class CabinetIR final:public ExternalCabinet{
    std::array<PartitionedIR,2> channels;
public:
    CabinetIR(const std::vector<float>& a,const std::vector<float>& b):channels{PartitionedIR(a),PartitionedIR(b)}{}
    float tick(float x,int ch)noexcept override{return channels[size_t(ch)].tick(x);}
};
// Offline bandlimited IR resampling. Normalize only if asked by caller.
inline std::vector<float> resampleIR(const std::vector<float>& a,double source,double dest){
    if(a.empty()||!std::isfinite(source)||!std::isfinite(dest)||source<8000||source>384000||dest<8000||dest>192000)throw std::runtime_error("Invalid IR sample rate");
    if(source==dest){if(a.size()>65536)throw std::runtime_error("IR exceeds 65536 samples");return a;}
    size_t count=size_t(std::ceil(a.size()*dest/source));if(count>65536)throw std::runtime_error("IR exceeds 65536 samples after resampling");
    std::vector<float> out(count);const double c=std::min(1.,dest/source),ratio=source/dest;constexpr int radius=24;
    auto sinc=[](double t){return std::abs(t)<1e-10?1.:std::sin(double(pi)*t)/(double(pi)*t);};
    for(size_t i=0;i<count;++i){double x=i*ratio,sum=0.;int j=int(std::floor(x));for(int k=j-radius+1;k<=j+radius;++k){double d=x-k;if(k>=0&&size_t(k)<a.size()&&std::abs(d)<radius)sum+=a[size_t(k)]*c*sinc(c*d)*sinc(d/radius);}out[i]=float(sum*ratio);}
    return out;
}
}
