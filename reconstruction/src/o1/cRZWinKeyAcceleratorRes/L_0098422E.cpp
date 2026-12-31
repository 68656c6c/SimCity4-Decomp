// flags: o1
#include "gzcom.h"

struct cIView {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void Draw(uint32_t) = 0; };

#pragma code_seg(".text$0098422E")
bool __stdcall DebugClassTag_0098422E(uint32_t obj)
{
    ((cIView *)obj)->Draw(0xada598);
    return true;
}
#pragma code_seg()
