#include "../Source/PresetBrowserLayout.h"
#include <cassert>
#include <set>
#include <string>
#include <iostream>
int main(){
    using namespace srvBrowser;
    assert(srv::programCount()==157);
    assert(originalFactoryMetadata.size()==size_t(srv::previousFactoryCount()));
    std::set<int> catalogueIds;
    for(const auto& row:originalFactoryMetadata){
        assert(catalogueIds.insert(row.stableId).second);
        assert(row.stableId!=42&&row.artist!=UnknownArtist&&row.group!=UnknownGroup);
        assert(row.localIndex>=0);
    }
    int counts[3]{},primary[3]{},archives[3]{};
    for(int i=0;i<srv::programCount();++i){
        auto m=factoryMetadata(i);
        int src=srv::programSource(i);
        assert(m.stableId==srv::stableProgramId(src));
        assert(m.artist==((src<77)?StevieRayVaughan:src<132?EricClapton:JimiHendrix));
        if(src<32)assert(m.group==OriginalLive&&m.localIndex==src);
        else if(src<43)assert(m.group==AlternateRig&&m.localIndex==src-32);
        else if(src<49)assert(m.group==CircuitRig&&m.localIndex==src-43);
        else if(src<75)assert(m.group==ResearchedSong&&m.localIndex==src-49);
        else if(src<77)assert(m.group==MeasuredReference&&m.localIndex==src-75);
        else if(src<132)assert(m.group==ClaptonEra&&m.localIndex==src-77);
        else assert(m.group==HendrixEra&&m.localIndex==src-132);
        assert(m.artist==factoryArtist(src));
        assert(m.artist==factoryArtist(srv::primaryProgram(i)));
        assert(showsArtist(JimiHendrixBank,m.artist)==(src>=132));
        ++counts[m.artist];
        if(srv::archivedProgram(i))++archives[m.artist];else ++primary[m.artist];
        assert(isFactoryMenuId(factoryMenuId(i),srv::programCount()));
    }
    assert(counts[0]==91&&counts[1]==41&&counts[2]==25);
    assert(primary[0]==51&&primary[1]==22&&archives[0]==40&&archives[1]==19&&primary[2]==25&&archives[2]==0);
    assert(factoryArtist(-1)==UnknownArtist&&factoryArtist(157)==UnknownArtist);
    assert(metadataForStableId(42).artist==UnknownArtist);
    assert(std::string(artistName(JimiHendrix))=="Jimi Hendrix");
    assert(showsArtist(Artists,JimiHendrix)&&showsArtist(JimiHendrixBank,JimiHendrix));
    assert(!showsArtist(StevieRayVaughanBank,JimiHendrix)&&!showsArtist(EricClaptonBank,JimiHendrix));
    assert(!showsUsers(JimiHendrixBank));
    assert(!showsResearchNotice(Artists)&&!showsResearchNotice(JimiHendrixBank));
    assert(!showsResearchNotice(Favorites)&&!showsResearchNotice(User)&&!showsResearchNotice(EricClaptonBank));
    assert(researchNoticeMenuId<openClaptonBank&&openClaptonBank<userMenuBase);
    assert(!isFactoryMenuId(researchNoticeMenuId,132)&&!isFactoryMenuId(0,132));
    // Any factory, restored host rig or user record remains visually blank
    // until a deliberate successful editor operation (not a menu refresh).
    PresetSelection startup;
    const int defaultId=factoryMenuId(49);
    assert(startup.displayId(defaultId)==0); // Texas Flood / Studio
    for(int i=0;i<srv::programCount();++i)assert(startup.displayId(factoryMenuId(i))==0);
    assert(startup.displayId(userMenuBase)==0&&startup.displayId(0)==0);
    startup.explicitChoice();
    assert(startup.displayId(defaultId)==defaultId);
    assert(startup.displayId(0)==0); // filtered out
    assert(startup.displayId(defaultId)==defaultId); // filter cleared
    assert(startup.displayId(userMenuBase+3)==userMenuBase+3);
    PresetSelection reopened;
    assert(reopened.displayId(defaultId)==0&&reopened.displayId(userMenuBase)==0);
    std::cout<<"157 metadata entries by permanent IDs/inheritance; unchanged 73 prior primary and 59 archive, independent 25-preset Hendrix bank, blank startup/restore/filter and explicit selection passed.\n";
}
