#include "gzcom.h"

struct cThing {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual uint32_t VirtualFunc(uint32_t) = 0; // slot 12 (0x30)
    uint32_t IsTickable();
};

#pragma code_seg(".text$00518330")
uint32_t cThing::IsTickable()
{
    return VirtualFunc(1);
}
#pragma code_seg()
