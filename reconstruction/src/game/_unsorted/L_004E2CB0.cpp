#include "gzcom.h"

struct cIUnknown_004E2CB0 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0;
    virtual void Draw() = 0; }; // slot 13 (0x34)

struct cClass8B817C32_A93FAC_004E2CB0
{
    void Unknown05();
};

#pragma code_seg(".text$004E2CB0")
void cClass8B817C32_A93FAC_004E2CB0::Unknown05()
{
    cIUnknown_004E2CB0 *obj = *reinterpret_cast<cIUnknown_004E2CB0 **>(0xb43d44);
    obj->Draw();
}
#pragma code_seg()
