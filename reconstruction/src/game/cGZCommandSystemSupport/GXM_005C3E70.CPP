#include "gzcom.h"

struct cThing_005C3E70 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual uint32_t Method(uint32_t) = 0; // slot 4 (0x10)
    void Func();
};

#pragma code_seg(".text$005C3E70")
void cThing_005C3E70::Func()
{
    if (this)
        Method(1);
}
#pragma code_seg()
