#include "gzcom.h"

struct cIThing_006BD740 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
    virtual void Call() = 0; };

struct cOwner_006BD740
{
    uint8_t pad0[0x28];
    cIThing_006BD740 *thing;
    void GetLandValue();
};

#pragma code_seg(".text$006BD740")
void cOwner_006BD740::GetLandValue()
{
    return thing->Call();
}
#pragma code_seg()
