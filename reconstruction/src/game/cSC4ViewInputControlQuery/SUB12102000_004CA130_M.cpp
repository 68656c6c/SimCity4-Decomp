#include <string>
#include "cRZString.h"
#include "cSLString.h"
struct sTextKey {
    int a, b, c;
    sTextKey() : a(0), b(0), c(0) {}
};
struct cIGZUnknown;
struct cISC4Thing {
    virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual cIGZUnknown* GetProperties();
};
bool GetTextKey(cIGZUnknown* props, unsigned int id, sTextKey* key); // 0x5fd5b0
bool ShowText(int a, int b, cSLString* text);                          // 0x4c3c00
// @place 004CA130 ?ShowThingText@@YA_NHH_NPAUcISC4Thing@@@Z
bool ShowThingText(int a, int b, bool enabled, cISC4Thing* thing)
{
    if (enabled) {
        sTextKey key;
        if (GetTextKey(thing->GetProperties(), 0xaa5c23fa, &key)) {
            cSLString text(key.b, key.c, true);
            return ShowText(a, b, &text);
        }
        return false;
    }
    return true;
}
// submitted: noratheexplora
