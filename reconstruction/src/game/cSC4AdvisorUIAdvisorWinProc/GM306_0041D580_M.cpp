#include "SC4MessageIDs.h"
struct G306N_0041D580 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void Reg(void*, unsigned); virtual void Unreg(void*, unsigned); };
extern G306N_0041D580 *DAT_00b43ccc;
struct G306S_0041D580 {
    char unknown_0x00[4]; char sub[0x50]; bool on;
    void F(bool reg);
};
#pragma code_seg(".text$0041D580")
void G306S_0041D580::F(bool reg)
{
    G306N_0041D580 *n = DAT_00b43ccc;
    if (reg) {
        if (!on) {
            on = true;
            if (n) {
                n->Reg(sub, kSC4MessageAdvisors_AdviceRemovedAll);
                n->Reg(sub, kSC4MessageAdvisors_AdviceRemoved);
                n->Reg(sub, kSC4MessageAdvisors_AdviceAdded);
                n->Reg(sub, 0x426841a1);
                n->Reg(sub, kSC4MessageAdviseList_RemoveCommand);
            }
        }
    } else if (on) {
        on = false;
        if (n) {
            n->Unreg(sub, kSC4MessageAdvisors_AdviceRemovedAll);
            n->Unreg(sub, kSC4MessageAdvisors_AdviceRemoved);
            n->Unreg(sub, kSC4MessageAdvisors_AdviceAdded);
            n->Unreg(sub, 0x426841a1);
            n->Unreg(sub, kSC4MessageAdviseList_RemoveCommand);
        }
    }
}
#pragma code_seg()
