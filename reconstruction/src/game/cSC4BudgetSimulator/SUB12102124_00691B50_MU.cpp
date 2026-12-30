#include <map>
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"

struct cSC4Named_00691B50 { virtual void v0_00691B50(); virtual void v1_00691B50(); virtual void v2_00691B50(); virtual void v3(); virtual void GetName(cIGZString& out); };
typedef std::map<uint32_t, cSC4Named_00691B50*> NamedMap_00691B50;
struct Owner_00691B50 {
    char pad_0xad[0x54];
    NamedMap_00691B50 items;
    cSC4Named_00691B50* Find(cIGZString* name);
};
#pragma code_seg(".text$00691B50")
cSC4Named_00691B50* Owner_00691B50::Find(cIGZString* name)
{
    cRZString key(*name);
    key.MakeLower();
    NamedMap_00691B50::iterator end = items.end();
    for (NamedMap_00691B50::iterator it = items.begin(); it != end; ++it) {
        cSC4Named_00691B50* v = (*it).second;
        cRZString nm;
        v->GetName(nm);
        nm.MakeLower();
        if (nm.find(key) == 0)
            return v;
    }
    return 0;
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
