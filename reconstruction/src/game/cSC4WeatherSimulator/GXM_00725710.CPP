#include "gzcom.h"

struct cTarget_00725710 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0;
    virtual uint32_t Slot22(uint32_t) = 0;
    uint32_t GetWindAtCell(uint32_t a, uint32_t b, uint32_t c);
};

#pragma code_seg(".text$00725710")
uint32_t cTarget_00725710::GetWindAtCell(uint32_t a, uint32_t b, uint32_t c)
{
    uint32_t v = c;
    return Slot22(v);
}
#pragma code_seg()
