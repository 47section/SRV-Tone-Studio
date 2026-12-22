#pragma once
#include <JuceHeader.h>
#include "CabPhotoLayout.h"

namespace srvCabUi {
inline juce::Rectangle<int> at(Rect r,juce::Point<int> origin){
    return {r.x+origin.x,r.y+origin.y,r.w,r.h};
}
}
