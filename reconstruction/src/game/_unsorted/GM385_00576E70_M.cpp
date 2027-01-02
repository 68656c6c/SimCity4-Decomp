#include "SC4MessageIDs.h"
struct Msg_00576E70 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual unsigned Type();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void *S9();
    virtual void *S10();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual int S14();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual int S19();
};
struct Rl_00576E70 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void S3(); };
struct A576_00576E70 { int f0, f4, f8; bool F(Msg_00576E70 *m); };
#pragma code_seg(".text$00576E70")
bool A576_00576E70::F(Msg_00576E70 *m)
{
    switch (m->Type()) {
    case kSC4MessageEffectDone:
        if (m->S9() == (void *)((char *)this - 0xc))
            ((Rl_00576E70 *)((char *)this - 4))->S3();
        break;
    case kSC4MessageEffectLocation:
        if (m->S10() == (void *)((char *)this - 0xc)) {
            f4 = m->S14();
            f8 = m->S19();
            return true;
        }
        break;
    }
    return true;
}
#pragma code_seg()

