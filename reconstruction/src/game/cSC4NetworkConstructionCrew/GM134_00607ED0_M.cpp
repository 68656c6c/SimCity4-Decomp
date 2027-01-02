#include "SC4MessageIDs.h"
struct G134M_00607ED0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual unsigned GetType();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual unsigned S28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual unsigned S38();
};
struct G134C_00607ED0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void S14();
    void A_00607DA0(unsigned);
    void B_00607C30(unsigned);
    bool DoMessage(G134M_00607ED0 *m);
};
#pragma code_seg(".text$00607ED0")
bool G134C_00607ED0::DoMessage(G134M_00607ED0 *m)
{
    switch (m->GetType()) {
    case kSC4MessagePreCityShutdown: S14(); break;
    case kSC4MessageAnimationTick: B_00607C30(m->S38()); break;
    case kSC4MessageRemoveOccupant: A_00607DA0(m->S28()); break;
    }
    return true;
}
#pragma code_seg()
