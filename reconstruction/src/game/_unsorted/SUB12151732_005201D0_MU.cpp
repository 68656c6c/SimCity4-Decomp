#include <string>
#include <list>
#include <hash_map>
#include "gzcom.h"
typedef std::hash_map<std::string, cIGZUnknown *> NameMap_005201D0_005201D0;
typedef std::hash_map<unsigned long, cIGZUnknown *> IdMap_005201D0_005201D0;
struct Mgr2_005201D0_005201D0 {
    char pad_0x0[0x4c];
    NameMap_005201D0_005201D0 byName;
    NameMap_005201D0_005201D0 byName2;
    IdMap_005201D0_005201D0 byId;
    std::list<cIGZUnknown *> others;
    void Shutdown();
};
#pragma code_seg(".text$005201D0")
void Mgr2_005201D0_005201D0::Shutdown()
{
    NameMap_005201D0_005201D0::const_iterator it;
    for (it = byName.begin(); it != byName.end(); ++it)
        if ((*it).second)
            (*it).second->Release();
    byName.clear();
    NameMap_005201D0_005201D0::iterator it2;
    for (it2 = byName2.begin(); it2 != byName2.end(); ++it2)
        if ((*it2).second)
            (*it2).second->Release();
    byName2.clear();
    IdMap_005201D0_005201D0::iterator it3;
    for (it3 = byId.begin(); it3 != byId.end(); ++it3)
        if ((*it3).second)
            (*it3).second->Release();
    byId.clear();
    for (std::list<cIGZUnknown *>::iterator it4 = others.begin(); it4 != others.end(); ++it4)
        if (*it4)
            (*it4)->Release();
    others.clear();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
