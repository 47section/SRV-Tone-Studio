#include "../Source/SignalFlowLayout.h"
#include <cassert>
#include <iostream>
using namespace srvFlow;
int main(){
    int count=0;
    for(int w=1132;w<=1532;w+=10)for(int h=528;h<=778;h+=10){
        auto l=layout(w,h);
        assert(l.outer.contains(l.title)&&l.outer.contains(l.subtitle)&&l.outer.contains(l.footer));
        assert(l.title.bottom()<=l.subtitle.y);
        for(int i=0;i<inputs;++i){
            assert(l.outer.contains(l.input[i])&&l.input[i].w>=140&&l.input[i].h==43);
            if(i)assert(l.input[i-1].right()<l.input[i].x);
        }
        for(int i=0;i<chains;++i)for(int j=0;j<stages;++j){
            auto cell=l.chain[i][j];
            assert(l.outer.contains(cell)&&cell.w>=145&&cell.h>=57);
            assert(cell.x>l.feedX&&cell.right()<l.routeX);
            if(i)assert(l.chain[i-1][j].bottom()<cell.y);
            if(j)assert(l.chain[i][j-1].right()<cell.x);
        }
        assert(l.input.back().bottom()<l.chain[0][0].y);
        assert(l.routeY>l.chain.back().back().bottom());
        for(int i=0;i<outputs;++i){
            assert(l.outer.contains(l.output[i])&&l.output[i].w>=220);
            assert(l.output[i].y>l.routeY&&l.output[i].bottom()<l.footer.y);
            if(i)assert(l.output[i-1].right()<l.output[i].x);
        }
        ++count;
    }
    std::cout<<count<<" Signal Flow diagram layouts passed.\n";
}
