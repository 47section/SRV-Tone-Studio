#pragma once
#include "EditorLayout.h"
#include <algorithm>
namespace srvFlow {
using srvUi::Rect;
inline constexpr int chains=4, stages=6, inputs=4, outputs=4;
struct Layout {
    Rect outer,title,subtitle,footer;
    std::array<Rect,inputs> input{};
    std::array<std::array<Rect,stages>,chains> chain{};
    std::array<Rect,outputs> output{};
    int feedX=0,routeX=0,routeY=0;
};
// Coordinates are in the logical workspace. All stage cells maintain the
// same dimensions and remain safely inside the supported editor sizes.
inline constexpr Layout layout(int w,int h) {
    Layout l{};
    l.outer={0,0,w,h};
    l.title={12,2,w-24,23};
    l.subtitle={12,25,w-24,20};
    const int top=49, inputHeight=43, inputGap=24, inputW=std::min(172,(w-100-3*inputGap)/inputs);
    for(int i=0;i<inputs;++i)l.input[i]={46+i*(inputW+inputGap),top,inputW,inputHeight};
    l.feedX=24;l.routeX=w-24;
    const int rowTop=top+inputHeight+23;
    const int outputTop=h-106;
    const int rowH=std::min(73,(outputTop-rowTop-22)/chains);
    const int rowGap=7;
    const int left=46,gap=18,cellW=(w-left-50-(stages-1)*gap)/stages;
    for(int r=0;r<chains;++r)for(int c=0;c<stages;++c)
        l.chain[r][c]={left+c*(cellW+gap),rowTop+r*rowH,cellW,rowH-rowGap};
    l.routeY=outputTop-10;
    const int outGap=26,outW=(w-48-(outputs-1)*outGap)/outputs;
    for(int i=0;i<outputs;++i)l.output[i]={24+i*(outW+outGap),outputTop,outW,49};
    l.footer={10,h-51,w-20,49};
    return l;
}
}
