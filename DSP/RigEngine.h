#pragma once
#include "RigUtilities.h"
namespace srv {
using StemOutputs=std::array<std::array<float*,2>,laneCount>;
class RigEngine {
    // Fixed working chunks regardless of host block size. All audio buffers
    // are allocated on prepare (or are embedded arrays), not in process().
    static constexpr int chunkSize=256;
    using Buffer=std::array<std::array<float,chunkSize>,2>;
    struct Lane {
        Engine engine;
        FeedbackReturn feedback;float levelTrim=1;
        std::array<Ring,2> alignment;
        float fader=0,pan=0,pol=1,delay=0;
        bool audible=false,initialized=false;
        void prepare(float fs){
            engine.prepare(fs);feedback.prepare(fs);levelTrim=1;for(auto& d:alignment)d.prepare(size_t(.02f*fs)+8);
            fader=0;pan=0;pol=1;delay=0;audible=initialized=false;
        }
    };
    std::array<Lane,laneCount> lanes{};
    Engine global, legacy;
    std::array<std::array<float,Engine::latencySamples>,2> dryDelay{},legacyDelay{};
    int dryPos=0,legacyPos=0;
    Buffer source{},work{},sum{};
    std::array<Buffer,2> auxInput{};
    std::array<SharedReverb,2> aux{};
    std::array<PickupLoad,2> pickup{};
    std::array<std::array<float,2>,laneCount> sendSmooth{};
    std::array<float,laneCount> peaks{},rotorHz{},rotorAngle{},hornHz{},hornAngle{};
    std::array<float,laneCount> splitPeaks{},preFaderPeaks{};
    std::array<double,laneCount> preFaderEnergy{};
    std::array<uint64_t,laneCount> preFaderSamples{};
    unsigned audibleMask=0;
    float fs=48000,sm=.001f,mainGain=1,legacyMainGain=1;
    std::array<float,2> sideGain{{1,1}},legacySideGain{{1,1}};
    bool legacyFirst=true;
    bool ready=false,first=true;float guardGain=1,trim=1,preLimit=0,reduction=1;
    float fixedDelay(float x,int ch,int pos,std::array<std::array<float,Engine::latencySamples>,2>& d) noexcept {
        float y=d[size_t(ch)][size_t(pos)];d[size_t(ch)][size_t(pos)]=x;return y;
    }
public:
    static constexpr int latencySamples=2*Engine::latencySamples;
    void prepare(double rate){
        fs=std::isfinite(rate)?std::clamp(float(rate),8000.f,192000.f):48000.f;
        sm=1-std::exp(-1.f/(.014f*fs));
        for(auto& lane:lanes)lane.prepare(fs);
        global.prepare(fs);legacy.prepare(fs);
        for(auto& a:aux)a.prepare(fs);for(auto& f:pickup)f.prepare(fs);for(auto& x:sendSmooth)x.fill(0);
        for(auto& a:dryDelay)a.fill(0);
        for(auto& a:legacyDelay)a.fill(0);
        dryPos=legacyPos=0;guardGain=trim=reduction=1;preLimit=0;ready=true;first=legacyFirst=true;peaks.fill(0);rotorHz.fill(0);rotorAngle.fill(0);hornHz.fill(0);hornAngle.fill(0);
    }
    bool isPrepared()const noexcept{return ready;}
    const auto& laneInputPeaks()const noexcept{return splitPeaks;}
    const auto& lanePreFaderPeaks()const noexcept{return preFaderPeaks;}
    const auto& laneEnergy()const noexcept{return preFaderEnergy;}
    const auto& laneSamples()const noexcept{return preFaderSamples;}
    unsigned activeMask()const noexcept{return audibleMask;}
    const auto& lanePeaks()const noexcept{return peaks;}
    const auto& motorRates()const noexcept{return rotorHz;}
    const auto& motorAngles()const noexcept{return rotorAngle;}
    const auto& hornMotorRates()const noexcept{return hornHz;}
    const auto& hornMotorAngles()const noexcept{return hornAngle;}
    float preLimiterPeak()const noexcept{return preLimit;}
    float headroomGain()const noexcept{return reduction;}
    void process(float* const* io,int chs,int n,const RigSettings& settings,const std::array<ExternalLane,laneCount>* external=nullptr,const StemOutputs* stems=nullptr) noexcept{
        if(!ready||!io||chs<1||chs>2||n<=0)return;
        for(int ch=0;ch<chs;++ch)if(!io[ch])return;
        if(stems)for(auto& pair:*stems)for(auto* ptr:pair)if(ptr)std::fill_n(ptr,n,0.f);
        auto hasStem=[&](int l){return stems&&(*stems)[l][0]&&(*stems)[l][1];};
        const bool isLegacy=safeSpec(mainSpecs[rigMode],settings.main[rigMode])<.5f;
        peaks.fill(0);splitPeaks.fill(0);preFaderPeaks.fill(0);preFaderEnergy.fill(0);preFaderSamples.fill(0);audibleMask=0;preLimit=0;reduction=1;
        const std::array<float,2> sideTarget{{gain(safeSpec(mainSpecs[mainLeft],settings.main[mainLeft])),
            gain(safeSpec(mainSpecs[mainRight],settings.main[mainRight]))}};
        const float load=effectiveInputLoadK(settings);
        for(auto& f:pickup)f.configure(settings.studio.pickup,load);
        if(isLegacy){
            rotorHz.fill(0);rotorAngle.fill(0);hornHz.fill(0);hornAngle.fill(0);
            const float target=gain(safeSpec(mainSpecs[legacyMainLevel],settings.main[legacyMainLevel]));
            if(legacyFirst){legacyMainGain=target;legacySideGain=sideTarget;legacyFirst=false;}
            for(int c=0;c<chs;++c)if(pickup[c].active())for(int i=0;i<n;++i)io[c][i]=pickup[c].tick(io[c][i]);
            EngineOptions opts;opts.fx=&settings.lanes[0].fx;opts.cabExtra=&settings.lanes[0].cabExtra;opts.sss=sssConfig(settings.lanes[0].circuit,int(safeValue(ampModel,settings.lanes[0].tone[ampModel])));opts.sss.refined=studioValue(detailSpec,settings.studio.ampDetail[0])>.5f;opts.external=external?&(*external)[0]:nullptr;opts.bb=bbConfig(settings.lanes[0].circuit,int(safeValue(ampModel,settings.lanes[0].tone[ampModel])));opts.vintageAmp=vintageConfig(settings.lanes[0].circuit);opts.idleThresholdDb=boardValue(settings.lanes[0].board,idleGateDb);opts.namTone=&settings.lanes[0].namTone;legacy.process(io,chs,n,settings.lanes[0].tone,opts);
            for(int i=0;i<n;++i){
                legacyMainGain+=sm*(target-legacyMainGain);
                for(int ch=0;ch<chs;++ch)legacySideGain[ch]+=sm*(sideTarget[ch]-legacySideGain[ch]);
                for(int ch=0;ch<chs;++ch){float y=fixedDelay(io[ch][i],ch,legacyPos,legacyDelay);const int route=int(cabValue(settings.lanes[0].cabExtra,laneRoute));
                    if(hasStem(0)&&route>0){(*stems)[0][ch][i]=y;if(chs==1)(*stems)[0][1][i]=y;}
                    const float g=legacyMainGain*legacySideGain[ch];
                    io[ch][i]=hasStem(0)&&route==2?0.f:(g==1.f?y:limiter(y*g));peaks[0]=std::max(peaks[0],std::abs(y));}
                if(++legacyPos==Engine::latencySamples)legacyPos=0;
            }return;
        }
        for(int a=0;a<2;++a)aux[a].configure(settings.studio.aux[a]);
        const bool auxActive=aux[0].active()||aux[1].active();
        const auto globalTone=legacyGlobalTone(settings);
        const bool front=safeSpec(mainSpecs[frontOn],settings.main[frontOn])>.5f;
        bool anySolo=false;
        for(auto& s:settings.lanes)if(safeSpec(mixSpecs[enabled],s.mix[enabled])>.5f&&safeSpec(mixSpecs[solo],s.mix[solo])>.5f)anySolo=true;
        const bool mono=chs==2&&settings.performance[monoDI]>.5f;
        const bool protect=settings.performance[autoHeadroom]>.5f;
        const float outGain=gain(safeSpec(mainSpecs[mainLevel],settings.main[mainLevel]));
        float weight=0;for(int idx=0;idx<laneCount;++idx){auto& l=settings.lanes[idx];if(l.mix[enabled]>.5f&&l.mix[mute]<.5f&&(!anySolo||l.mix[solo]>.5f)&&(!hasStem(idx)||cabValue(l.cabExtra,laneRoute)<1.5f))weight+=gain(safeSpec(mixSpecs[level],l.mix[level]))*gain(circuitValue(l.circuit,chainLevelTrim));}
        const float trimTarget=protect?std::min(1.f,.88f/std::max(.001f,weight*outGain*(chs==1?sideTarget[0]:std::max(sideTarget[0],sideTarget[1])))):1.f;
        if(first){mainGain=outGain;sideGain=sideTarget;trim=trimTarget;first=false;}
        for(int start=0;start<n;start+=chunkSize){
            const int count=std::min(chunkSize,n-start);
            for(int ch=0;ch<chs;++ch){std::copy_n(io[ch]+start,count,source[size_t(ch)].data());std::fill_n(sum[size_t(ch)].data(),count,0.f);}
            // Keep fixed dry latency history warm even when using the global pedalboard.
            if(mono)std::copy_n(source[0].data(),count,source[1].data());
            if(auxActive)for(auto& a:auxInput)for(auto& c:a)std::fill_n(c.data(),count,0.f);
            for(int ch=0;ch<chs;++ch)if(pickup[ch].active())for(int i=0;i<count;++i)source[ch][i]=pickup[ch].tick(source[ch][i]);
            for(int i=0;i<count;++i){
                for(int ch=0;ch<chs;++ch){float y=fixedDelay(clean(source[size_t(ch)][size_t(i)]),ch,dryPos,dryDelay);if(!front)source[size_t(ch)][size_t(i)]=y;}
                if(++dryPos==Engine::latencySamples)dryPos=0;
            }
            float* src[]{source[0].data(),source[1].data()};
            if(front){EngineOptions o{nullptr,true,true,&settings.frontBoard,{},nullptr,nullptr,mono};
                o.refinedTS=studioValue(detailSpec,settings.studio.tsDetail[0])>.5f;
                global.process(src,chs,count,globalTone,o);}
            for(int l=0;l<laneCount;++l){
                auto& state=lanes[size_t(l)];const auto& config=settings.lanes[size_t(l)];
                auto v=[&](MixParam p){return safeSpec(mixSpecs[p],config.mix[p]);};
                const int route=int(cabValue(config.cabExtra,laneRoute));const bool split=hasStem(l)&&route>0;
                const bool main=!split||route!=2;
                const bool active=v(enabled)>.5f;
                const bool audible=active&&v(mute)<.5f&&(!anySolo||v(solo)>.5f);
                if(audible)audibleMask|=1u<<l;
                const float levelGoal=gain(circuitValue(config.circuit,chainLevelTrim));
                const float g=audible?gain(v(level)):0.f, p=percent(v(pan)), pol=v(polarity)>.5f?-1.f:1.f, delayTarget=v(alignMs)*fs*.001f;
                if(!state.initialized){state.fader=g;state.pan=p;state.pol=pol;state.delay=delayTarget;state.levelTrim=levelGoal;state.initialized=true;}
                if(!audible&&std::abs(state.fader)<.0001f){rotorHz[l]=hornHz[l]=0;if(state.feedback.active())state.feedback.reset();continue;} // no DSP for dormant lanes
                for(int ch=0;ch<chs;++ch)std::copy_n(src[ch],count,work[size_t(ch)].data());
                float* w[]{work[0].data(),work[1].data()};
                if(audible)for(int ch=0;ch<chs;++ch)for(int i=0;i<count;++i)splitPeaks[l]=std::max(splitPeaks[l],std::abs(src[ch][i]));
                state.feedback.configure(circuitValue(config.circuit,acousticFeedback),circuitValue(config.circuit,feedbackHz),
                    circuitValue(config.circuit,loopFeedback),circuitValue(config.circuit,loopDelay));
                if(state.feedback.active())state.feedback.add(w,chs,count);
                auto rotaryConfig=rotarySettings(config);
                EngineOptions o{&rotaryConfig,false,true,&config.board,ampConfig(config.circuit,int(safeValue(ampModel,config.tone[ampModel]))),external?&(*external)[size_t(l)]:nullptr,&config.fx,mono,&config.cabExtra,sssConfig(config.circuit,int(safeValue(ampModel,config.tone[ampModel])))};
                o.vintageAmp=vintageConfig(config.circuit);
                o.namTone=&config.namTone;
                o.idleThresholdDb=boardValue(config.board,idleGateDb);
                o.bb=bbConfig(config.circuit,int(safeValue(ampModel,config.tone[ampModel])));
                o.circuitAmp.refined=studioValue(detailSpec,settings.studio.ampDetail[l])>.5f;
                o.sss.refined=o.circuitAmp.refined;
                o.refinedTS=studioValue(detailSpec,settings.studio.tsDetail[l+1])>.5f;
                state.engine.process(w,chs,count,config.tone,o);
                if(state.feedback.active())state.feedback.store(w,chs,count);
                std::array<float,2> sendGoal{};for(int a=0;a<2;++a)sendGoal[a]=main?studioValue(sendSpec,settings.studio.sends[l][a])*.01f:0.f;
                rotorHz[size_t(l)]=state.engine.physicalRotorHz();rotorAngle[size_t(l)]=state.engine.physicalRotorAngle();
                hornHz[size_t(l)]=state.engine.physicalHornHz();hornAngle[size_t(l)]=state.engine.physicalHornAngle();
                for(int i=0;i<count;++i){
                    state.fader+=sm*(g-state.fader);state.levelTrim+=sm*(levelGoal-state.levelTrim);state.pan+=sm*(p-state.pan);state.pol+=sm*(pol-state.pol);
                    state.delay+=sm*(delayTarget-state.delay);
                    if(auxActive)for(int a=0;a<2;++a)sendSmooth[l][a]+=sm*(sendGoal[a]-sendSmooth[l][a]);
                    // Center = unity each side, simple non-boosting stereo balance.
                    for(int ch=0;ch<chs;++ch){
                        float x=clean(w[ch][i]);
                        if(audible){preFaderPeaks[l]=std::max(preFaderPeaks[l],std::abs(x));preFaderEnergy[l]+=double(x)*x;++preFaderSamples[l];}
                        if(state.levelTrim!=1.f)x*=state.levelTrim;
                        auto& d=state.alignment[size_t(ch)];
                        // Zero delay is exact. Fractional transition from 0 to 1 avoids a discontinuity.
                        float aligned=state.delay>=1?d.read(state.delay):mix(x,d.read(1),state.delay);
                        d.write(x);
                        const float bal=chs==1?1.f:(ch==0?1-std::max(0.f,state.pan):1+std::min(0.f,state.pan));
                        float y=aligned*state.fader*state.pol*bal;if(main)sum[size_t(ch)][size_t(i)]+=y;
                        if(auxActive&&main)for(int a=0;a<2;++a)if(aux[a].active()){
                            auxInput[a][ch][i]+=y*sendSmooth[l][a];
                            if(chs==1)auxInput[a][1][i]+=y*sendSmooth[l][a];
                        }
                        if(split){(*stems)[l][ch][start+i]=y;if(chs==1)(*stems)[l][1][start+i]=y;}
                        peaks[size_t(l)]=std::max(peaks[size_t(l)],std::abs(y));
                    }
                }
            }
            for(int i=0;i<count;++i){
                mainGain+=sm*(outGain-mainGain);
                for(int ch=0;ch<chs;++ch)sideGain[ch]+=sm*(sideTarget[ch]-sideGain[ch]);
                if(auxActive)for(int a=0;a<2;++a)if(aux[a].active()){
                    auto wet=aux[a].tick(auxInput[a][0][i],auxInput[a][1][i]);
                    if(chs==1)sum[0][i]+=.5f*(wet[0]+wet[1]);
                    else for(int ch=0;ch<2;++ch)sum[ch][i]+=wet[ch];
                }
                float pk=0;for(int ch=0;ch<chs;++ch)pk=std::max(pk,std::abs(sum[size_t(ch)][size_t(i)]*mainGain*sideGain[ch]));
                preLimit=std::max(preLimit,pk);float g=1;
                if(protect){
                    trim+=sm*(trimTarget-trim);
                    const float need=std::min(1.f,.90f/std::max(1e-9f,pk*trim));
                    guardGain=need<guardGain?need:guardGain+sm*.12f*(need-guardGain);
                    g=trim*guardGain;reduction=std::min(reduction,g);
                }else {trim=guardGain=1;}
                for(int ch=0;ch<chs;++ch)io[ch][start+i]=limiter(sum[size_t(ch)][size_t(i)]*mainGain*sideGain[ch]*g);
            }
        }
    }
};
}
