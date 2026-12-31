#include "gzcom.h"

struct cThing_00604D50 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void g(uint32_t) = 0; // slot 8 (0x20)
    void h();
};

#pragma code_seg(".text$00604D50")
void cThing_00604D50::h()
{
    g(0x400000);
}
#pragma code_seg()
