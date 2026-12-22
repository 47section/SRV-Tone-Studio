#pragma once
#include "FactoryArtistCatalog.h"

namespace srvBrowser {
// Presentation-only IDs; neither host program indices nor persisted preset
// IDs depend on the browser. Future artists can append their factory tones.
enum Bank { Artists=1, User=2, Favorites=3, StevieRayVaughanBank=4, EricClaptonBank=5, JimiHendrixBank=6, NamCaptures=7 };
inline constexpr int researchNoticeMenuId=998;
inline constexpr int openClaptonBank=999;
inline constexpr int userMenuBase=1000;
inline Artist factoryArtist(int programIndex){return factoryMetadata(programIndex).artist;}
inline constexpr const char* artistName(Artist a){
    return a==StevieRayVaughan?"Stevie Ray Vaughan":a==EricClapton?"Eric Clapton":a==JimiHendrix?"Jimi Hendrix":"Unclassified";
}
inline constexpr bool showsArtist(int bank,Artist artist){
    return artist!=UnknownArtist&&(bank==Artists||bank==Favorites||
        (bank==StevieRayVaughanBank&&artist==StevieRayVaughan)||
        (bank==EricClaptonBank&&artist==EricClapton)||
        (bank==JimiHendrixBank&&artist==JimiHendrix));
}
inline constexpr bool showsUsers(int bank){return bank==Artists||bank==User||bank==Favorites;}
inline int presentationOrder(int programIndex){
    if(srv::archivedProgram(programIndex))return programIndex;
    // Put revised songs in their historical order, not at the end of each
    // album or era merely because their safe program slots were appended.
    for(int i=0;i<srv::previousFactoryCount();++i)
        if(srv::primaryProgram(i)==programIndex)return i;
    return programIndex;
}
// Browser-only selection state. Audio and persisted factoryBase are never
// reset to a sentinel. An editor opens blank even on host/session restore;
// an explicit successful UI load/save activates display for that editor.
struct PresetSelection {
    bool chosen=false;
    void explicitChoice() noexcept {chosen=true;}
    constexpr int displayId(int visibleId) const noexcept {return chosen&&visibleId>0?visibleId:0;}
};
inline constexpr bool showsResearchNotice(int bank) noexcept {
    return false; // v0.21.3 now ships playable Hendrix programs
}
inline constexpr int factoryMenuId(int index){return index+1;}
inline constexpr bool isFactoryMenuId(int id,int count){return id>0&&id<=count&&id<researchNoticeMenuId;}
}
