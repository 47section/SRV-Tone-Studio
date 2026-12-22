#pragma once
#include <JuceHeader.h>
#include <cmath>
#include "SignalFlowLayout.h"
#include "DeviceArt.h"
namespace srvFlow {
inline juce::Rectangle<float> rect(Rect r,juce::Point<int> p) {
    return {float(r.x+p.x),float(r.y+p.y),float(r.w),float(r.h)};
}
inline void card(juce::Graphics& g,juce::Rectangle<float> r,const juce::String& a,const juce::String& b,juce::Colour accent,bool isLane=false){
    g.setColour(isLane?juce::Colour(0xff344743):juce::Colour(0xff242d2e));g.fillRoundedRectangle(r,5);
    g.setColour(accent.withAlpha(.75f));g.drawRoundedRectangle(r.reduced(.5f),5,1);
    g.setColour(accent);g.fillRoundedRectangle(r.withWidth(3).reduced(0,4),1.5f);
    const auto label=r.reduced(5,3);
    // Avoid overlapping the two label rows on the supported smaller window.
    srvArt::text(g,a,label.withHeight(label.getHeight()*.53f),isLane?15.f:13.f,juce::Colour(0xfff1eee3));
    srvArt::text(g,b,label.withTrimmedTop(label.getHeight()*.53f),10.5f,juce::Colour(0xffb9c6c4));
}
inline void arrow(juce::Graphics& g,float x1,float y1,float x2,float y2,juce::Colour c){
    g.setColour(c);
    g.drawArrow(juce::Line<float>(x1,y1,x2,y2),1.5f,6.f,7.f);
}
inline void line(juce::Graphics& g,float x1,float y1,float x2,float y2,juce::Colour c){
    g.setColour(c);g.drawLine(x1,y1,x2,y2,1.5f);
}
// Dotted connections are routing choices, NOT a shared stereo mix bus.
inline void routeLine(juce::Graphics& g,float x1,float y1,float x2,float y2,juce::Colour c){
    const float dx=x2-x1,dy=y2-y1,len=std::sqrt(dx*dx+dy*dy);
    if(len<=0.f)return;
    const float ux=dx/len,uy=dy/len;
    for(float i=0.f;i<len;i+=8.f){
        const float j=std::min(i+4.f,len);
        line(g,x1+ux*i,y1+uy*i,x1+ux*j,y1+uy*j,c);
    }
}
inline void paint(juce::Graphics& g,juce::Rectangle<int> bounds,bool standalone,bool original){
    const auto l=layout(bounds.getWidth(),bounds.getHeight());
    const auto p=bounds.getPosition();const auto r=[&](Rect b){return rect(b,p);};
    const auto gold=juce::Colour(0xffd9b675),cyan=juce::Colour(0xff8dbec7),green=juce::Colour(0xff8dc6a1),
        purple=juce::Colour(0xffb4a6dc),wire=juce::Colour(0xff9cb2ac),faint=juce::Colour(0xffb2bcba);
    g.setColour(juce::Colour(0xff1b2223));g.fillRoundedRectangle(bounds.toFloat(),6);
    srvArt::text(g,"SIGNAL FLOW",r(l.title),17.f,gold);
    srvArt::text(g,original?"Modern engine reference - this saved original session uses Signal Chain A only.":
        "One input, four independent processing chains, independently routed stereo outputs.",r(l.subtitle),12.f,faint);
    const char* inTitle[]{"Guitar input","Pickup loading","Global pedals","Parallel split"};
    const char* inSub[]{"DI / input channels","Impedance + cable","Ordered, optional","Same input to A-D"};
    for(int i=0;i<inputs;++i){
        card(g,r(l.input[i]),inTitle[i],inSub[i],gold);
        if(i){auto a=r(l.input[i-1]),b=r(l.input[i]);arrow(g,a.getRight(),a.getCentreY(),b.getX()-2,b.getCentreY(),gold);}
    }
    const auto split=r(l.input[inputs-1]);
    const float feed=float(p.x+l.feedX), route=float(p.x+l.routeX);
    const float feedY=split.getBottom()+10;
    line(g,split.getCentreX(),split.getBottom(),split.getCentreX(),feedY,wire);
    line(g,split.getCentreX(),feedY,feed,feedY,wire);
    line(g,feed,feedY,feed,r(l.chain[chains-1][0]).getCentreY(),wire);
    const char* stageTitle[]{"","Chain pedals","Amp / NAM","Cab / IR + rotary","Post-cab effects","Mixer / routing"};
    const char* stageSub[]{"Independent rig","Input trim + ordered pedals","Circuit / NAM + EQ","Stationary + rotor","Ordered FX + output trim","Level, align, polarity, pan"};
    for(int i=0;i<chains;++i){
        for(int j=0;j<stages;++j){
            auto tile=r(l.chain[i][j]);
            const auto name=j==0?juce::String("Signal Chain ")+juce::String::charToString(juce::juce_wchar('A'+i)):juce::String(stageTitle[j]);
            card(g,tile,name,stageSub[j],j==0?green:j==2?gold:j==3?cyan:j==4?purple:wire,j==0);
            if(j)arrow(g,r(l.chain[i][j-1]).getRight(),tile.getCentreY(),tile.getX()-2,tile.getCentreY(),wire);
        }
        auto first=r(l.chain[i][0]),last=r(l.chain[i][stages-1]);
        arrow(g,feed,first.getCentreY(),first.getX()-2,first.getCentreY(),wire);
        routeLine(g,last.getRight(),last.getCentreY(),route,last.getCentreY(),cyan);
    }
    const float branch=float(p.y+l.routeY);
    routeLine(g,route,r(l.chain[0][stages-1]).getCentreY(),route,branch,cyan);
    auto stem=r(l.output[0]),aux=r(l.output[1]),sum=r(l.output[2]),out=r(l.output[3]);
    // Route fan-out is a symbolic control junction, not a pre-stem audio sum.
    routeLine(g,route,branch,standalone?aux.getCentreX():stem.getCentreX(),branch,cyan);
    if(!standalone)arrow(g,stem.getCentreX(),branch,stem.getCentreX(),stem.getY()-2,cyan);
    arrow(g,aux.getCentreX(),branch,aux.getCentreX(),aux.getY()-2,purple);
    arrow(g,sum.getCentreX(),branch,sum.getCentreX(),sum.getY()-2,green);
    card(g,stem,standalone?"DAW stems (VST3 only)":"Independent DAW stems",standalone?"Not used in standalone":"One stereo pair per chain",standalone?faint:cyan);
    card(g,aux,"Aux A / B reverb","Main-routed, post-fader/pan",purple);
    card(g,sum,"Main stereo sum","Direct + wet returns",green);
    card(g,out,"Main L / R output","Side trims, master, limiter",gold);
    arrow(g,aux.getRight(),aux.getCentreY(),sum.getX()-2,sum.getCentreY(),purple);
    arrow(g,sum.getRight(),sum.getCentreY(),out.getX()-2,out.getCentreY(),green);
    auto note=r(l.footer);
    srvArt::text(g,"Dotted lines: independent routing choices. Aux sends are main-routed only; DAW stems exclude shared returns and master.",
        note.removeFromTop(16.f),11.f,faint);
    srvArt::text(g,"Rotary splits before the cab / IR and recombines before the post effects. Full-rig NAM bypasses native cab / rotary.",
        note.removeFromTop(16.f),11.f,faint);
    srvArt::text(g,"Optional feedback returns the processed chain to its own input, before mixer/aux routing (feedback review pending).",
        note,11.f,faint);
}
}
