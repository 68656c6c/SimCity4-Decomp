#include "gzcom.h"

struct cIView_0082C360 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void Call() = 0; }; // slot 12 (0x30)

struct cOwner_0082C360
{
    uint8_t pad0[0x28];
    cIView_0082C360 *obj; // +0x28

    void SetGradientTransform();
};

#pragma code_seg(".text$0082C360")
void cOwner_0082C360::SetGradientTransform()
{
    return obj->Call();
}
#pragma code_seg()
