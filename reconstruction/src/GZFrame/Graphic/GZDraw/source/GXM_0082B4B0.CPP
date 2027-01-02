#include "gzcom.h"

struct cTarget_0082B4B0 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0;
    virtual void Method() = 0; }; // slot 23 (0x5c)

struct cOwner_0082B4B0
{
    uint8_t pad0[0x14];
    cTarget_0082B4B0 *target;      // +0x14
    uint8_t pad1[0x30];
    uint8_t flag;         // +0x48
    void Func();
};

#pragma code_seg(".text$0082B4B0")
void cOwner_0082B4B0::Func()
{
    flag = 1;
    target->Method();
}
#pragma code_seg()
