#include "SC4MessageIDs.h"
struct M86_00701F20 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual unsigned vfn_0x10(); };
struct P86_00701F20 { void F_006E9BD0(); void F_00701BB0(); };
struct C86_00701F20 { char unknown_0x00[0x5c]; char f5c; bool DoMessage(M86_00701F20 *m); bool F_006EA1C0(M86_00701F20 *m); };
#pragma code_seg(".text$00701F20")
bool C86_00701F20::DoMessage(M86_00701F20 *m)
{
    switch (m->vfn_0x10()) {
    case kSC4MessageLongTerrainOperationEnd:
        ((P86_00701F20*)((char*)this - 8))->F_00701BB0();
        f5c = 1;
        break;
    case kSC4MessageGrowSeaport:
        ((P86_00701F20*)((char*)this - 4))->F_006E9BD0();
        break;
    default:
        return F_006EA1C0(m);
    }
    return true;
}
#pragma code_seg()
