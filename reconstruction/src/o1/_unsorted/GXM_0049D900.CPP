// flags: o1
#include "gzcom.h"

struct cIUnknownSlot3_0049D900 { virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void Do() = 0; }; // slot 3 (0xc)

#pragma code_seg(".text$0049D900")
bool FUN_0049d900_0049D900(cIUnknownSlot3_0049D900 *obj)
{
    obj->Do();
    return true;
}
#pragma code_seg()
