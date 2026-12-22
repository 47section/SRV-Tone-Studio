#pragma once
#include <JuceHeader.h>
#include "EditorLayout.h"

namespace srvArt {
inline const juce::Colour ivory{0xfff1e9d9}, bronze{0xffd3aa70}, dark{0xff15191a};
inline void text(juce::Graphics& g,juce::String s,juce::Rectangle<float> r,float size,juce::Colour c=ivory){
    g.setColour(c);g.setFont(juce::Font(juce::FontOptions(size)));g.drawFittedText(s,r.toNearestInt(),juce::Justification::centred,1);
}
inline void chassis(juce::Graphics& g,juce::Rectangle<float> r,juce::Colour c,float rad=5){
    g.setColour(juce::Colours::black.withAlpha(.50f));g.fillRoundedRectangle(r.translated(2,3),rad);
    g.setGradientFill(juce::ColourGradient(c.brighter(.19f),r.getX(),r.getY(),c.darker(.30f),r.getRight(),r.getBottom(),false));
    g.fillRoundedRectangle(r,rad);g.setColour(c.brighter(.45f));g.drawRoundedRectangle(r,rad,1);
}
inline void screw(juce::Graphics& g,float x,float y,float radius=2){
    g.setColour(juce::Colour(0xffb0a79b));g.fillEllipse(x-radius,y-radius,2*radius,2*radius);
    g.setColour(juce::Colour(0xffe0dfd1).withAlpha(.45f));g.drawEllipse(x-radius,y-radius,2.f*radius,2.f*radius,.65f);
    g.setColour(juce::Colour(0xff424446));g.drawLine(x-radius*.65f,y,x+radius*.65f,y,.8f);
    g.drawLine(x,y-radius*.47f,x,y+radius*.47f,.7f);
}
inline void grill(juce::Graphics& g,juce::Rectangle<float> r,juce::Colour c){
    g.setColour(c);g.fillRoundedRectangle(r,2);
    g.setColour(c.brighter(.22f).withAlpha(.7f));
    for(float x=r.getX()+2;x<r.getRight()-1;x+=3.5f)g.drawVerticalLine(int(x),r.getY()+1,r.getBottom()-1);
    g.setColour(c.darker(.4f).withAlpha(.55f));
    for(float y=r.getY()+2;y<r.getBottom()-1;y+=3.5f)g.drawHorizontalLine(int(y),r.getX()+1,r.getRight()-1);
}
inline juce::Colour ampColor(int a){
    if(a==2)return juce::Colour(0xffa9814e);
    if(a==3)return juce::Colour(0xff403e45);
    if(a==5)return juce::Colour(0xff252e2d);
    if(a==4)return juce::Colour(0xff332e28);
    if(a==7)return juce::Colour(0xff554637);
    return juce::Colour(0xff262a29);
}
inline juce::Colour faceColor(int a){
    if(a==4||a==7||a==2)return juce::Colour(0xff9a783e);
    if(a==5||a==3)return juce::Colour(0xff4c5051);
    return juce::Colour(0xff121618);
}
inline const char* ampName(int a){
    constexpr const char* names[]{"Super Reverb style","Vibroverb style","Bassman style","Boutique Overdrive","Major style","Steel String Clean","Twin Reverb style","British Club Clean"};
    return names[juce::jlimit(0,7,a)];
}
// Original hand-drawn amp-head enclosure. Speakers live exclusively in cab().
inline void powerLamp(juce::Graphics& g,float x,float y,float radius,bool on){
    auto lens=juce::Rectangle<float>(x-radius,y-radius,radius*2.f,radius*2.f);
    g.setColour(juce::Colour(0xff070a0b));g.fillEllipse(lens.expanded(2.6f));
    g.setColour(juce::Colour(0xff7c7670));g.drawEllipse(lens.expanded(1.6f),.9f);
    if(on){g.setColour(juce::Colour(0xffbe3125).withAlpha(.18f));g.fillEllipse(lens.expanded(3.5f));}
    g.setGradientFill(juce::ColourGradient(on?juce::Colour(0xffff8271):juce::Colour(0xff57302d),x,y-radius,
        on?juce::Colour(0xffb61915):juce::Colour(0xff241a19),x,y+radius,false));
    g.fillEllipse(lens);g.setColour((on?juce::Colour(0xffffb0a1):juce::Colour(0xff85524d)).withAlpha(.8f));
    g.fillEllipse(juce::Rectangle<float>(x-radius*.5f,y-radius*.62f,radius*.75f,radius*.35f));
}
inline void ampHeadShell(juce::Graphics& g,juce::Rectangle<float> r,int a){
    if(r.getWidth()<12.f||r.getHeight()<12.f)return;
    const bool small=r.getHeight()<80.f;
    const float border=small?4.5f:15.f,rad=small?4.f:10.f;
    const auto covering=a==2?juce::Colour(0xff675038):ampColor(a).darker(.27f);
    chassis(g,r,covering,rad);
    // Deterministic, subtle leather/tweed embossing on the enclosure only.
    for(float y=r.getY()+3.f;y<r.getBottom()-2.f;y+=5.f){
        for(float x=r.getX()+3.f;x<r.getRight()-2.f;x+=7.f){
            if(x>r.getX()+border&&x<r.getRight()-border&&y>r.getY()+border&&y<r.getBottom()-border)continue;
            const unsigned seed=unsigned(x*13.f+y*29.f);
            const float alpha=float((seed*17u)%7u+1u)*.012f;
            g.setColour(juce::Colours::white.withAlpha(alpha));
            g.fillRect(juce::Rectangle<float>(x,y,1.2f,.85f));
        }
    }
    auto inset=r.reduced(border);
    g.setColour(juce::Colour(0xff0c0f10));g.fillRoundedRectangle(inset.expanded(1.5f),3.f);
    g.setColour((a==2||a==4||a==7)?juce::Colour(0xffc4a46e):juce::Colour(0xff777b76));
    g.drawRoundedRectangle(inset.expanded(.7f),2.5f,1.1f);
    auto f=faceColor(a);if(a==2||a==4||a==7)f=juce::Colour(0xff534631);
    g.setGradientFill(juce::ColourGradient(f.brighter(.13f),inset.getX(),inset.getY(),f.darker(.21f),inset.getX(),inset.getBottom(),false));
    g.fillRoundedRectangle(inset,2.f);
    // Beveled hardware corners maintain a real head silhouette.
    if(!small){
        auto face=inset.reduced(6.f);g.setColour(juce::Colour(0xff7b7c70).withAlpha(.32f));g.drawRoundedRectangle(face,2.f,.7f);
        for(float xx:{r.getX()+8.f,r.getRight()-8.f})for(float yy:{r.getY()+8.f,r.getBottom()-8.f}){
            g.setColour(juce::Colour(0xff33393a));g.fillRoundedRectangle(juce::Rectangle<float>(xx-5.f,yy-5.f,10.f,10.f),3.f);
            screw(g,xx,yy,2.3f);
        }
        g.setColour(juce::Colour(0xff9fa09a).withAlpha(.15f));
        g.drawLine(inset.getX()+10.f,inset.getY()+47.f,inset.getRight()-10.f,inset.getY()+47.f,1.f);
    }
}
inline void amp(juce::Graphics& g,juce::Rectangle<float> r,int a,bool on,float drive){
    if(r.getWidth()<10.f||r.getHeight()<10.f)return;
    ampHeadShell(g,r,a);auto strip=r.reduced(7.f,6.f);
    const int count=a==0||a==6?9:a==1?7:a==2?5:6;
    const float k=std::min(strip.getHeight()*.23f,(strip.getWidth()-26.f)/float(count*2+3));
    g.setColour(juce::Colour(0xff9d9e97));g.drawEllipse(strip.getX()+2.f,strip.getCentreY()-2.5f,5.f,5.f,1.f);
    for(int i=0;i<count;++i){
        float x=strip.getX()+strip.getWidth()*(.12f+i*.68f/float(count)),y=strip.getCentreY()+2.f;
        g.setColour(juce::Colour(0xff070909));g.fillEllipse(x-k,y-k,2.f*k,2.f*k);
        g.setColour(juce::Colour(0xff787d76));g.drawEllipse(x-k,y-k,2.f*k,2.f*k,.7f);
        float angle=i==0?drive*.24f-1.2f:.4f;
        g.setColour(ivory);g.drawLine(x,y,x+k*.83f*std::sin(angle),y-k*.83f*std::cos(angle),1.f);
    }
    powerLamp(g,strip.getRight()-5.f,strip.getY()+5.f,3.4f,on);
}
// Original hardware-inspired enclosures; type-specific construction is
// drawn behind the native JUCE controls rather than baked into a screenshot.
inline void pedalShell(juce::Graphics& g,juce::Rectangle<float> r,int i,juce::Colour c){
    const bool compact=i==6||i==7||i==9, wah=i==2, fuzz=i==4||i==5;
    const float rad=fuzz?(i==4?22.f:15.f):wah?11.f:i==6?4.f:compact?9.f:7.f;
    auto outer=r.reduced(2.f,1.f);chassis(g,outer,c.darker(.25f),rad);
    auto deck=outer.reduced(5.f,6.f);
    g.setGradientFill(juce::ColourGradient(c.brighter(.26f),deck.getX(),deck.getY(),c.darker(.12f),deck.getRight(),deck.getBottom(),false));
    g.fillRoundedRectangle(deck,rad-2.f);g.setColour(c.brighter(.45f));g.drawRoundedRectangle(deck,rad-2.f,1.f);
    for(float xx:{outer.getX()+10.f,outer.getRight()-10.f})for(float yy:{outer.getY()+10.f,outer.getBottom()-10.f})screw(g,xx,yy,2.f);
    // Recessed side-mounted jack sockets, silver ferrules and cable tips.
    for(float x:{outer.getX(),outer.getRight()-5.f}){
        auto jack=juce::Rectangle<float>(x,outer.getY()+outer.getHeight()*.43f,5.f,18.f);
        g.setColour(juce::Colour(0xffa7a8a3));g.fillRoundedRectangle(jack,1.5f);
        g.setColour(juce::Colour(0xff272c2d));g.fillRect(jack.reduced(1.f,4.f));
        g.setColour(juce::Colour(0xffd3d5cc));g.drawRoundedRectangle(jack,1.5f,.7f);
    }
    auto foot=deck.removeFromBottom(wah?58.f:compact?56.f:46.f).reduced(1.f,1.f);
    if(wah||compact){
        g.setColour(juce::Colour(0xff171a19));g.fillRoundedRectangle(foot,5.f);
        g.setColour(juce::Colour(0xff595e58));for(float y=foot.getY()+5.f;y<foot.getBottom()-3.f;y+=5.f)g.drawLine(foot.getX()+7.f,y,foot.getRight()-7.f,y,1.2f);
        g.setColour(juce::Colour(0xff101311));g.drawRoundedRectangle(foot,5.f,1.f);
        if(i==7||i==9){auto plate=foot.withTrimmedBottom(foot.getHeight()-9.f);g.setColour(juce::Colour(0xffb6b8b0));g.fillRoundedRectangle(plate,2.f);}
    }else{
        g.setColour(c.darker(.38f));g.fillRoundedRectangle(foot,rad*.45f);
        if(fuzz){g.setColour(c.brighter(.25f));g.drawRoundedRectangle(foot.reduced(2.f),rad*.4f,1.f);}
    }
    // Model-family-specific face detailing kept clear of knob hit areas.
    if(i==6){g.setColour(juce::Colour(0xff658d55));g.drawRoundedRectangle(deck.reduced(1.f),3.f,1.2f);}
    if(i==9){g.setColour(juce::Colour(0xffc0c5b8));g.drawRoundedRectangle(deck.reduced(2.f),4.f,1.4f);}
    if(fuzz){g.setColour(juce::Colour(0xffb7ab94).withAlpha(.35f));g.drawRoundedRectangle(outer.reduced(6.f),rad-4.f,.8f);}
    auto brand=outer.reduced(6.f).removeFromTop(28.f);
    g.setColour((compact?juce::Colour(0xff0f1612):c.darker(.42f)).withAlpha(.7f));g.fillRoundedRectangle(brand,4.f);
}
inline juce::Rectangle<int> rackPowerBounds(juce::Rectangle<int> card){
    const auto p=srvUi::photoRackPower(card.getHeight());
    return {card.getX()+p.x,card.getY()+p.y,p.w,p.h};
}
inline juce::Rectangle<float> rackTitleBounds(juce::Rectangle<float> card){
    const auto t=srvUi::photoRackTitle(int(card.getHeight()));
    return {card.getX()+float(t.x),card.getY()+float(t.y),float(t.w),float(t.h)};
}
inline void rackModule(juce::Graphics& g,juce::Rectangle<float> r,juce::Colour tint){
    if(r.getWidth()<48.f||r.getHeight()<24.f)return;
    chassis(g,r,juce::Colour(0xff1d2326),3.f);
    auto face=r.reduced(float(srvUi::rackFaceInset),float(srvUi::rackFaceVertical));
    // Anodized metal with a brushed finish, subdued tint and upper bevel.
    auto metal=tint.interpolatedWith(juce::Colour(0xff6d777b),.32f);
    g.setGradientFill(juce::ColourGradient(metal.brighter(.28f),face.getX(),face.getY(),metal.darker(.36f),face.getX(),face.getBottom(),false));
    g.fillRoundedRectangle(face,2.f);
    for(float y=face.getY()+2.f;y<face.getBottom()-1.f;y+=2.f){
        g.setColour((int(y)%4==0?juce::Colours::white:juce::Colours::black).withAlpha(.07f));
        g.drawHorizontalLine(int(y),face.getX()+1.f,face.getRight()-1.f);
    }
    g.setColour(juce::Colour(0xffb9c3c6).withAlpha(.38f));g.drawRoundedRectangle(face,2.f,.8f);
    auto plate=face;plate.removeFromRight(std::max(0.f,plate.getWidth()-float(srvUi::rackPlateWidth)));
    g.setColour(juce::Colour(0xff11181b).withAlpha(.66f));g.fillRoundedRectangle(plate.reduced(float(srvUi::rackPlateInset)),2.f);
    // Black 19-inch mounting ears and recessed elongated slots with screw heads.
    for(float xx:{r.getX()+3.f,r.getRight()-16.f}){
        auto ear=juce::Rectangle<float>(xx,r.getY()+3.f,13.f,r.getHeight()-6.f);
        g.setGradientFill(juce::ColourGradient(juce::Colour(0xff495153),ear.getX(),ear.getY(),juce::Colour(0xff161b1d),ear.getRight(),ear.getY(),false));g.fillRoundedRectangle(ear,2.f);
        for(float yy:{ear.getY()+9.f,ear.getBottom()-9.f}){
            auto slot=juce::Rectangle<float>(ear.getCentreX()-4.2f,yy-6.2f,8.4f,12.4f);
            g.setColour(juce::Colour(0xff0b0f11));g.fillRoundedRectangle(slot,3.f);
            g.setColour(juce::Colour(0xff687276));g.drawRoundedRectangle(slot,3.f,.7f);
            screw(g,ear.getCentreX(),yy,3.f);
        }
    }
    g.setColour(juce::Colours::black.withAlpha(.48f));g.drawHorizontalLine(int(face.getBottom()-1.f),face.getX()+3.f,face.getRight()-3.f);
}
inline void mixerStrip(juce::Graphics& g,juce::Rectangle<float> r,bool selected){
    auto colour=selected?juce::Colour(0xff354044):juce::Colour(0xff2b3235);
    chassis(g,r,colour,3.f);
    g.setColour(juce::Colour(0xff171c1e));g.fillRoundedRectangle(r.reduced(5.f).removeFromTop(25.f),3.f);
    g.setColour(selected?bronze:juce::Colour(0xff536064));g.fillRoundedRectangle(r.withHeight(3.f),1.f);
    // Dark channel rails and subtle dividers suggest a physical console.
    g.setColour(juce::Colour(0xff171d1e));g.drawVerticalLine(int(r.getX()+4.f),r.getY()+31.f,r.getBottom()-8.f);
    g.drawVerticalLine(int(r.getRight()-4.f),r.getY()+31.f,r.getBottom()-8.f);
}
inline void speaker(juce::Graphics& g,float cx,float cy,float rad){
    auto r=juce::Rectangle<float>(cx-rad,cy-rad,2*rad,2*rad);
    g.setColour(juce::Colour(0xff111515));g.fillEllipse(r);
    g.setGradientFill(juce::ColourGradient(juce::Colour(0xff555956),cx,cy-rad,juce::Colour(0xff252929),cx,cy+rad,false));g.fillEllipse(r.reduced(rad*.14f));
    for(int i=1;i<=3;++i){g.setColour(juce::Colour(0xffa9a89e).withAlpha(.07f));g.drawEllipse(r.reduced(rad*(.16f+i*.13f)),1.f);}
    auto dust=r.reduced(rad*.68f);g.setGradientFill(juce::ColourGradient(juce::Colour(0xff777875),dust.getX(),dust.getY(),juce::Colour(0xff1d2120),dust.getRight(),dust.getBottom(),false));g.fillEllipse(dust);
    g.setColour(juce::Colour(0xff171b1a));g.drawEllipse(dust,1.f);
    for(int j=0;j<4;++j){float a=float(j)*1.5707963f+.785398f;screw(g,cx+rad*.94f*std::cos(a),cy+rad*.94f*std::sin(a),1.5f);}
    g.setColour(juce::Colour(0xff73736c));g.drawEllipse(r,1);
}
inline void cab(juce::Graphics& g,juce::Rectangle<float> r,int c,float mic=35,bool exposed=false,int micType=0,bool drawMic=true){
    if(c==6){chassis(g,r,juce::Colour(0xff24292a));text(g,"CAB BYPASS",r,10,bronze);return;}
    chassis(g,r,juce::Colour(0xff232626));auto in=r.reduced(5);
    g.setColour(juce::Colour(0xffb4ad96).withAlpha(.65f));g.drawRoundedRectangle(in.expanded(1.f),2.f,1.f);
    grill(g,in,c==4?juce::Colour(0xff665546):c==2?juce::Colour(0xff5c5e60):juce::Colour(0xff77716b));
    int n=(c==0||c==2||c==4||c==7)?4:(c==3||c==9||c==10||c==11)?2:1;
    int cols=n==1||c==11?1:2, rows=n==4||c==11?2:1;
    float rad=std::min(in.getWidth()/cols,in.getHeight()/rows)*.43f;
    if(exposed)for(int i=0;i<n;++i)speaker(g,in.getX()+(float(i%cols)+.5f)*in.getWidth()/cols,in.getY()+(float(i/cols)+.5f)*in.getHeight()/rows,rad);
    else {g.setColour(juce::Colours::black.withAlpha(.25f));for(int i=0;i<n;++i)g.drawEllipse(juce::Rectangle<float>(in.getX()+(float(i%cols)+.5f)*in.getWidth()/cols-rad,in.getY()+(float(i/cols)+.5f)*in.getHeight()/rows-rad,2*rad,2*rad),1.5f);}
    if(r.getWidth()>50.f&&r.getHeight()>45.f){
        for(float x:{r.getX()+5.f,r.getRight()-5.f})for(float y:{r.getY()+5.f,r.getBottom()-5.f})screw(g,x,y,2.f);
    }
    if(exposed&&drawMic){
        // Mic illustration follows its selected transducer family, not a generic icon.
        float x=in.getX()+in.getWidth()*(.48f+.30f*mic*.01f),y=in.getCentreY();
        g.setColour(juce::Colours::black.withAlpha(.65f));g.drawLine(x+3,y+25,x+20,in.getBottom(),3);
        if(micType==1){
            chassis(g,{x-13,y-26,26,52},juce::Colour(0xff30383b),5);
            grill(g,{x-10,y-22,20,32},juce::Colour(0xff9b9e98));
        }else if(micType==2){
            chassis(g,{x-12,y-30,24,60},juce::Colour(0xffa7a394),6);
            grill(g,{x-10,y-27,20,25},juce::Colour(0xff6d7373));
            g.setColour(juce::Colour(0xff4a4f50));g.drawEllipse(x-17,y+3,34,18,2);
        }else{
            chassis(g,{x-6,y-21,12,43},juce::Colour(0xff313b40),5);
            grill(g,{x-8,y-24,16,15},juce::Colour(0xff777c78));
            g.setColour(juce::Colour(0xffb9c0b9));g.fillRect(juce::Rectangle<float>(x-6.0f,y-9.0f,12.0f,2.0f));
        }
        g.setColour(juce::Colour(0xff858b87));g.drawLine(x+3,y+24,x+23,in.getBottom(),2);
        text(g,micType==1?"RIBBON":micType==2?"CONDENSER":"DYNAMIC / 57 STYLE",in.removeFromBottom(19),11);
        auto corner=r.reduced(2);for(float px:{corner.getX()+5,corner.getRight()-5})for(float py:{corner.getY()+5,corner.getBottom()-5})screw(g,px,py,2.5f);
    }
}
inline juce::Colour pedalColor(int type){
    switch(type){case 1:return juce::Colour(0xff407c53);case 2:return juce::Colour(0xff307e49);case 3:return juce::Colour(0xff9f563d);case 4:return juce::Colour(0xff365d85);case 5:return juce::Colour(0xffa28b4e);default:return juce::Colour(0xff3b4141);}
}
inline void pedal(juce::Graphics& g,juce::Rectangle<float> r,int type,bool active){
    chassis(g,r,pedalColor(type),4);
    auto top=r.reduced(4);top.removeFromBottom(top.getHeight()*.35f);
    float rad=std::min(top.getWidth()*.12f,top.getHeight()*.34f);
    for(int i=0;i<3;++i){g.setColour(juce::Colour(0xff121515));g.fillEllipse(top.getX()+top.getWidth()*(.15f+i*.35f)-rad,top.getCentreY()-rad,rad*2,rad*2);}
    g.setColour(active?juce::Colour(0xffffbd56):juce::Colour(0xff342a23));g.fillEllipse(r.getCentreX()-2,r.getY()+3,4,4);
    g.setColour(juce::Colour(0xffc6c5bc));g.fillEllipse(r.getCentreX()-3,r.getBottom()-10,6,6);
}
inline void rotary(juce::Graphics& g,juce::Rectangle<float> r,float theta,bool active,bool detailed){
    chassis(g,r,juce::Colour(0xff282b2a));auto in=r.reduced(6);grill(g,in,juce::Colour(0xff55574e));
    if(detailed)for(float x:{r.getX()+5.f,r.getRight()-5.f})for(float y:{r.getY()+5.f,r.getBottom()-5.f})screw(g,x,y,2.3f);
    float rad=std::min(in.getWidth(),in.getHeight())*.39f,cx=in.getCentreX(),cy=in.getCentreY();
    g.setColour(juce::Colour(0xffb0a899));g.fillEllipse(cx-rad,cy-rad,2*rad,2*rad);
    juce::Path slot;slot.addCentredArc(cx,cy,rad*.88f,rad*.88f,0,theta-.55f,theta+.55f,true);
    g.setColour(juce::Colour(0xff252726));g.strokePath(slot,juce::PathStrokeType(rad*.35f));
    g.setColour(juce::Colour(0xff4e514e));g.fillEllipse(cx-rad*.15f,cy-rad*.15f,rad*.3f,rad*.3f);
    g.setColour(active?juce::Colour(0xffefb55d):juce::Colour(0xff574c37));g.fillEllipse(in.getRight()-6,in.getY(),5,5);
    if(detailed){text(g,"SLOT ROTOR",in.removeFromBottom(16),10,ivory);}
}
}
