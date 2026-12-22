#pragma once
#include <JuceHeader.h>
#include "../DSP/ExternalAudio.h"
namespace srv::local {
inline juce::var property(const juce::var& v,const char* name,juce::var fallback={}){
    if(auto* o=v.getDynamicObject()){auto id=juce::Identifier(name);if(o->hasProperty(id))return o->getProperty(id);}
    return fallback;
}
inline double numeric(const juce::var& v,const char* name){
    if(!v.isInt()&&!v.isInt64()&&!v.isDouble())throw std::runtime_error(std::string("Expected number: ")+name);
    double x=double(v);if(!std::isfinite(x))throw std::runtime_error(std::string("Non-finite value: ")+name);return x;
}
inline int integer(const juce::var& v,const char* name,int lo,int hi){
    double x=numeric(v,name);if(x<lo||x>hi||std::floor(x)!=x)throw std::runtime_error(std::string("Unsupported integer: ")+name);return int(x);
}
inline bool boolean(const juce::var& v,const char* name){
    if(!v.isBool())throw std::runtime_error(std::string("Expected boolean: ")+name);return bool(v);
}
inline bool nonNull(const juce::var& v,const char* name){return !property(v,name).isVoid();}
inline void onlyKeys(const juce::var& v,std::initializer_list<const char*> keys){
    auto* obj=v.getDynamicObject();if(!obj)throw std::runtime_error("Invalid NAM config object");
    const auto& props=obj->getProperties();
    for(int i=0;i<props.size();++i){
        bool found=false;auto name=props.getName(i).toString();
        for(const char* k:keys)if(name==k){found=true;break;}
        if(!found)throw std::runtime_error("Unsupported NAM configuration field: "+name.toStdString());
    }
}
inline std::unique_ptr<ExternalAmp> loadNAM(const juce::File& file,double hostRate,bool fullQuality=false,bool* suggestsCab=nullptr){
    if(!file.existsAsFile()||!file.hasFileExtension("nam")||file.getSize()<=0||file.getSize()>64*1024*1024)
        throw std::runtime_error("Select a valid .nam file (max 64 MB).");
    juce::var root;auto parsed=juce::JSON::parse(file.loadFileAsString(),root);
    if(parsed.failed()||!root.isObject())throw std::runtime_error("Invalid NAM JSON.");
    if(suggestsCab){auto gt=property(property(root,"metadata"),"gear_type").toString();*suggestsCab=gt=="amp_cab"||gt=="pedal_amp_cab"||gt=="full_rig";}
    if(property(root,"architecture").toString()=="SlimmableContainer"){
        const auto list=property(property(root,"config"),"submodels");const auto* subs=list.getArray();
        if(!subs||subs->isEmpty()||subs->size()>16)throw std::runtime_error("Unsupported NAM container");
        double best=2;juce::var chosen;const double wanted=fullQuality?1.:.5;
        for(const auto& sub:*subs){double threshold=numeric(property(sub,"max_value"),"max_value");if(threshold<=0||threshold>1)throw std::runtime_error("Invalid slimmable threshold");if(threshold>=wanted&&threshold<best){chosen=property(sub,"model");best=threshold;}}
        if(chosen.isVoid()||!chosen.isObject())throw std::runtime_error("No compatible NAM quality submodel");
        double outer=numeric(property(root,"sample_rate",48000),"container sample_rate");
        double inner=numeric(property(chosen,"sample_rate",48000),"submodel sample_rate");
        if(std::abs(outer-inner)>.1)throw std::runtime_error("Container sample rates differ");root=chosen;
    }
    auto version=property(root,"version").toString();if(!version.startsWith("0."))throw std::runtime_error("Unsupported NAM format version");
    double rate=48000;auto rateField=property(root,"sample_rate");if(!rateField.isVoid())rate=numeric(rateField,"sample_rate");
    if(rate<=0)rate=48000;if(std::abs(rate-hostRate)>.1)
        throw std::runtime_error("NAM capture sample rate "+std::to_string(int(rate))+" Hz does not match host. Set REAPER/project rate to match.");
    auto name=property(root,"architecture").toString();auto config=property(root,"config");auto weightVar=property(root,"weights");
    const auto* weights=weightVar.getArray();if(!weights||weights->isEmpty()||weights->size()>2000000)throw std::runtime_error("Unsupported NAM weight count");
    std::vector<float> w;w.reserve(size_t(weights->size()));for(const auto& v:*weights){auto d=numeric(v,"weight");if(std::abs(d)>10000)throw std::runtime_error("Invalid NAM weight range");w.push_back(float(d));}
    auto channel=[&](const char* k){return integer(property(config,k,1),k,1,1);};
    channel("in_channels");channel("out_channels");
    if(name=="LSTM"){
        onlyKeys(config,{"input_size","hidden_size","num_layers","in_channels","out_channels"});
        integer(property(config,"input_size"),"input_size",1,1);
        int layers=integer(property(config,"num_layers"),"num_layers",1,4),hidden=integer(property(config,"hidden_size"),"hidden_size",1,64);
        return std::make_unique<external::Capture>(std::make_unique<external::LSTM>(layers,hidden,w),std::make_unique<external::LSTM>(layers,hidden,w));
    }
    if(name=="WaveNet"){
        onlyKeys(config,{"layers","head","head_scale","in_channels","out_channels","condition_dsp"});
        if(nonNull(config,"head")||nonNull(config,"condition_dsp"))throw std::runtime_error("Classic WaveNet only: no top-level head or conditioning DSP.");
        const auto layersVar=property(config,"layers");auto* layers=layersVar.getArray();if(!layers||layers->isEmpty()||layers->size()>4)throw std::runtime_error("Unsupported WaveNet layers");
        std::vector<external::WaveSpec> specs;
        for(const auto& c:*layers){
            onlyKeys(c,{"input_size","condition_size","head_size","kernel_size","kernel_sizes","dilations","activation","gated","head_bias","channels","head","bottleneck","head1x1","layer1x1","groups_input","groups_input_mixin","conv_pre_film","conv_post_film","input_mixin_pre_film","input_mixin_post_film","activation_pre_film","activation_post_film","layer1x1_post_film","head1x1_post_film","gating_mode","secondary_activation","slimmable"});
            external::WaveSpec s;s.input=integer(property(c,"input_size"),"input_size",1,64);
            integer(property(c,"condition_size"),"condition_size",1,1);
            s.channels=integer(property(c,"channels"),"channels",1,64);
            if(integer(property(c,"bottleneck",s.channels),"bottleneck",1,64)!=s.channels)throw std::runtime_error("Bottleneck changes unsupported");
            integer(property(c,"groups_input",1),"groups_input",1,1);integer(property(c,"groups_input_mixin",1),"groups_input_mixin",1,1);
            auto disabled=[&](const char* k){auto v=property(c,k);if(!v.isVoid()&&boolean(property(v,"active",false),k))throw std::runtime_error(std::string("Unsupported active NAM feature: ")+k);};
            for(auto k:{"head1x1","conv_pre_film","conv_post_film","input_mixin_pre_film","input_mixin_post_film","activation_pre_film","activation_post_film","layer1x1_post_film","head1x1_post_film"})disabled(k);
            const auto layerProjection=property(c,"layer1x1");if(!layerProjection.isVoid()&&(!boolean(property(layerProjection,"active",true),"layer1x1")||integer(property(layerProjection,"groups",1),"groups",1,1)!=1))throw std::runtime_error("Unsupported layer projection");
            if(nonNull(c,"slimmable"))throw std::runtime_error("Unsupported in-model channel slicing");
            const auto head=property(c,"head");
            if(head.isObject()){onlyKeys(head,{"out_channels","kernel_size","bias"});s.head=integer(property(head,"out_channels"),"out_channels",1,64);s.headKernel=integer(property(head,"kernel_size",1),"head kernel",1,64);s.headBias=boolean(property(head,"bias",false),"head bias");}
            else {s.head=integer(property(c,"head_size"),"head_size",1,64);s.headBias=boolean(property(c,"head_bias",false),"head_bias");}
            s.gated=boolean(property(c,"gated",false),"gated");
            const auto dilVar=property(c,"dilations");auto* ds=dilVar.getArray();if(!ds||ds->isEmpty()||ds->size()>64)throw std::runtime_error("Unsupported WaveNet dilation count");
            for(auto& d:*ds)s.dilation.push_back(integer(d,"dilation",1,16384));
            const auto ks=property(c,"kernel_sizes");if(auto* a=ks.getArray()){if(a->size()!=ds->size())throw std::runtime_error("Kernel count mismatch");for(auto& v:*a)s.kernels.push_back(integer(v,"kernel size",1,64));}
            else s.kernel=integer(property(c,"kernel_size"),"kernel_size",1,64);
            const auto av=property(c,"activation");
            auto slope=[](const juce::var& a)->float{const auto type=a.isObject()?property(a,"type").toString():a.toString();if(type=="Tanh")return -1.f;if(type=="LeakyReLU"){const double q=numeric(property(a,"negative_slope",.01),"negative_slope");if(q<0||q>1)throw std::runtime_error("Invalid LeakyReLU slope");return float(q);}throw std::runtime_error("Unsupported WaveNet activation");};
            if(auto* a=av.getArray()){if(a->size()!=ds->size())throw std::runtime_error("Activation count mismatch");for(auto& v:*a)s.slopes.push_back(slope(v));}
            else s.slopes.assign(s.dilation.size(),slope(av));
            auto g=property(c,"gating_mode");if(auto* a=g.getArray()){if(a->size()!=ds->size())throw std::runtime_error("Gating count mismatch");for(auto& v:*a)if(v.toString()!="none")throw std::runtime_error("Unsupported modern gated model");}
            auto secondary=property(c,"secondary_activation");if(auto* a=secondary.getArray())for(auto& v:*a)if(!v.isVoid())throw std::runtime_error("Unsupported secondary activation");
            specs.push_back(std::move(s));
        }
        return std::make_unique<external::Capture>(std::make_unique<external::WaveNet>(specs,w),std::make_unique<external::WaveNet>(specs,w));
    }
    throw std::runtime_error("Unsupported NAM architecture. Classic WaveNet and mono LSTM are supported.");
}
inline std::unique_ptr<ExternalCabinet> loadIR(const juce::File& file,double hostRate){
    if(!file.existsAsFile()||file.getSize()<=0||file.getSize()>32*1024*1024||!file.hasFileExtension("wav;aif;aiff;flac"))
        throw std::runtime_error("Select a WAV, AIFF or FLAC cabinet impulse response.");
    juce::AudioFormatManager formats;formats.registerBasicFormats();
    std::unique_ptr<juce::AudioFormatReader> reader(formats.createReaderFor(file));
    if(!reader||reader->numChannels<1||reader->numChannels>2||reader->lengthInSamples<=0||reader->lengthInSamples>262144)
        throw std::runtime_error("Only bounded mono/stereo IR files are supported.");
    const int n=int(reader->lengthInSamples),ch=int(reader->numChannels);
    juce::AudioBuffer<float> audio(ch,n);
    if(!reader->read(&audio,0,n,0,true,ch>1))throw std::runtime_error("Cannot decode impulse response.");
    std::array<std::vector<float>,2> h;for(int i=0;i<ch;++i){
        const float* p=audio.getReadPointer(i);std::vector<float> raw(p,p+n);float peak=0;
        for(float x:raw){if(!std::isfinite(x))throw std::runtime_error("Non-finite IR data");peak=std::max(peak,std::abs(x));}
        if(peak<1e-9f)throw std::runtime_error("Impulse response is silent");
        h[i]=external::resampleIR(raw,reader->sampleRate,hostRate);
    }
    if(ch==1)h[1]=h[0];
    return std::make_unique<external::CabinetIR>(h[0],h[1]);
}
}
