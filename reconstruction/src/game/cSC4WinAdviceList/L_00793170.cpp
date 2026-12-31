#include "gzcom.h"

struct cIObject_00793170 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0;
    virtual void Draw() = 0; }; // slot 9 (0x24)

struct cOwner_00793170
{
    cIObject_00793170 *obj; // +0x04
    virtual void Forward();
};

#pragma code_seg(".text$00793170")
void cOwner_00793170::Forward()
{
    obj->Draw();
}
#pragma code_seg()
