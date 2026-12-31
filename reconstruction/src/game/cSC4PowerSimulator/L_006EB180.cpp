#include "gzcom.h"

struct cTarget_006EB180 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0;
    virtual void Call() = 0;
};

struct cOwner_006EB180
{
    uint8_t pad0[0x20];
    cTarget_006EB180 *target;

    void GetFundingPercent();
};

#pragma code_seg(".text$006EB180")
void cOwner_006EB180::GetFundingPercent()
{
    target->Call();
}
#pragma code_seg()
