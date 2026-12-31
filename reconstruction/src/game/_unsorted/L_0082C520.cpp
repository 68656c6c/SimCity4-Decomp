#include "gzcom.h"

struct cTarget_0082C520 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void Method() = 0; // slot 16 (0x40)
};

struct cOwner_0082C520
{
    uint8_t pad0[0x28];
    cTarget_0082C520 *target; // +0x28

    void Forward();
};

#pragma code_seg(".text$0082C520")
void cOwner_0082C520::Forward()
{
    target->Method();
}
#pragma code_seg()
