#include <string>
#include "cRZString.h"
#include "cSCPropertyHelp.h"
#include "cGZPersistResourceKey.h"
#include "cSLString.h"
class cISCPropertyHolder;
struct cISC4Thing {
    virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual cISCPropertyHolder* GetProperties();
};
bool ShowText(int a, int b, cSLString* text);                          // 0x4c3c00
// @place 004CA130 ?ShowThingText@@YA_NHH_NPAUcISC4Thing@@@Z
bool ShowThingText(int a, int b, bool enabled, cISC4Thing* thing)
{
    if (enabled) {
        cGZPersistResourceKey key;
        if (cSCPropertyHelp::GetPropertyValue(thing->GetProperties(), 0xaa5c23fa, key)) {
            cSLString text(key.group, key.instance, true);
            return ShowText(a, b, &text);
        }
        return false;
    }
    return true;
}
