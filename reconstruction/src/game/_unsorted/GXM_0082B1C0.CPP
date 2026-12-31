#include "gzcom.h"

struct cOwner_0082B1C0 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual uint32_t* Get() = 0; // slot 12 (0x30)
    uint32_t Calc();
};

#pragma code_seg(".text$0082B1C0")
uint32_t cOwner_0082B1C0::Calc()
{
    uint32_t* p = Get();
    uint32_t v = p[2];
    return v - p[0];
}
#pragma code_seg()
