#pragma once
#include "AmpPanelLayout.h"
namespace srvLanePanel {
using srvUi::Rect;
enum Panel {Super,Vibro,Tweed,Dumbo,Major,Twin,Club,Generic,Bluesbreaker,Jtm100,Champ5F1,HD130,AC30,DualShowman,SuperLead,SilverChamp,Filmo,Silvertone,PanelCount};
struct Mapping{Panel panel;int lampX;int lampY;int lensDiameter;};
inline constexpr std::array<Mapping,srvAmp::ModelCount> mappings{{
    {Super,1954,129,66},{Vibro,1946,129,66},{Tweed,1242,51,46},
    {Dumbo,1954,128,66},{Major,1940,128,66},{Dumbo,1954,128,66},
    {Twin,1945,128,66},{Club,1928,128,70},{Generic,0,0,0},
    {Dumbo,1954,128,66},{Bluesbreaker,1951,128,66},
    {Jtm100,1449,71,49},{Champ5F1,1422,69,48},{HD130,1454,58,46},
    {AC30,1442,66,46},{DualShowman,1465,58,44},{SuperLead,1448,65,48},{SilverChamp,1437,65,48},
    {Jtm100,1449,71,49},{Jtm100,1449,71,49},{SuperLead,1448,65,48},{DualShowman,1465,58,44},
    {Filmo,255,320,118},{Silvertone,1257,357,62}
}};
inline constexpr Mapping mapping(int model){return mappings[std::clamp(model,0,int(srvAmp::ModelCount)-1)];}
inline constexpr Rect fit(Rect area,int width,int height){
    if(width<=0||height<=0||area.w<=0||area.h<=0)return {};
    const int w=std::min(area.w,area.h*width/height),h=w*height/width;
    return {area.x+(area.w-w)/2,area.y+(area.h-h)/2,w,h};
}
}
