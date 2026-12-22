#include "../Source/PresetBrowserLayout.h"
#include "../DSP/RigParameters.h"
#include <cassert>
#include <iostream>
#include <set>
#include <string>
int main(){
    using namespace srvBrowser;
    assert(srv::srvProgramCount()==77&&srv::previousFactoryCount()==112);
    static_assert(StevieRayVaughan<EricClapton,"Artist ordering");
    assert(std::string(artistName(StevieRayVaughan))=="Stevie Ray Vaughan");
    assert(std::string(artistName(EricClapton))=="Eric Clapton");
    std::set<int> menuIds,stableIds;
    int counts[6]{};
    for(int i=0;i<srv::previousFactoryCount();++i){
        assert(factoryArtist(i)==(i<77?StevieRayVaughan:EricClapton));
        int id=factoryMenuId(i);
        assert(id==i+1&&isFactoryMenuId(id,srv::programCount()));
        assert(menuIds.insert(id).second&&stableIds.insert(srv::stableProgramId(i)).second);
        for(int bank=Artists;bank<=EricClaptonBank;++bank)
            counts[bank]+=showsArtist(bank,factoryArtist(i));
    }
    assert(counts[Artists]==112&&counts[StevieRayVaughanBank]==77&&counts[EricClaptonBank]==35);
    assert(counts[User]==0&&counts[Favorites]==112);
    assert(showsUsers(Artists)&&showsUsers(User)&&showsUsers(Favorites));
    assert(!showsUsers(StevieRayVaughanBank)&&!showsUsers(EricClaptonBank));
    assert(showsArtist(Artists,EricClapton)&&showsArtist(EricClaptonBank,EricClapton));
    assert(!showsArtist(StevieRayVaughanBank,EricClapton));
    assert(!isFactoryMenuId(0,srv::programCount()));
    assert(!isFactoryMenuId(openClaptonBank,srv::programCount())&&openClaptonBank<userMenuBase);
    assert(!isFactoryMenuId(userMenuBase,srv::programCount()));
    std::cout<<"77 unchanged SRV factory IDs, 35 appended Clapton IDs and unique stable IDs, SRV/Clapton artist filters, User/Favorites, and non-program navigation IDs passed.\n";
}
