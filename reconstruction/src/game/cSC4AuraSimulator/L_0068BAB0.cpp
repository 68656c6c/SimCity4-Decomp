#include "gzcom.h"

struct cTarget_0068BAB0 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
    virtual uint32_t Func() = 0; // slot 7 (offset 0x1c)
};

struct cOwner_0068BAB0
{
    uint8_t pad0[0x40];
    cTarget_0068BAB0 *target; // +0x40
    uint32_t Forward();
};

#pragma code_seg(".text$0068BAB0")
uint32_t cOwner_0068BAB0::Forward()
{
    return target->Func();
}
#pragma code_seg()
