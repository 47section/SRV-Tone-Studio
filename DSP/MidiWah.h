#pragma once
#include "Parameters.h"
namespace srv {
inline constexpr std::array<Spec,6> midiSpecs{{
    {"midiWahChannel","MIDI channel (0 = Omni)",Group::Pedals,0,16,1,0,"",nullptr},
    {"midiWahGlobal","Global wah CC (-1 = Off)",Group::Pedals,-1,127,1,-1,"",nullptr},
    {"midiWahA","Chain A wah CC (-1 = Off)",Group::Pedals,-1,127,1,-1,"",nullptr},
    {"midiWahB","Chain B wah CC (-1 = Off)",Group::Pedals,-1,127,1,-1,"",nullptr},
    {"midiWahC","Chain C wah CC (-1 = Off)",Group::Pedals,-1,127,1,-1,"",nullptr},
    {"midiWahD","Chain D wah CC (-1 = Off)",Group::Pedals,-1,127,1,-1,"",nullptr}
}};
struct MidiWah {
    int channel=-1,cc=-2;float manual=-1,position=-1;
    void configure(int ch,int control,float base)noexcept{
        // A preset/automation/manual adjustment releases the last MIDI position.
        if(channel!=ch||cc!=control||manual!=base){position=-1;channel=ch;cc=control;manual=base;}
    }
    bool receive(int ch,int control,int value)noexcept{
        if(cc<0||control!=cc||ch<1||ch>16||(channel!=0&&ch!=channel)||value<0||value>127)return false;
        position=100.f*float(value)/127.f;return true;
    }
    float effective()const noexcept{return position>=0?position:manual;}
};
}
