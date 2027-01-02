#include "gzcom.h"

struct cIObject_007FC2D0 { virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual uint32_t Get() = 0; };

struct cOwner_007FC2D0
{
    uint8_t pad0[0x30];
    cIObject_007FC2D0 *obj;
    uint32_t DrawPrims();
};

#pragma code_seg(".text$007FC2D0")
uint32_t cOwner_007FC2D0::DrawPrims()
{
    return obj->Get();
}
#pragma code_seg()
