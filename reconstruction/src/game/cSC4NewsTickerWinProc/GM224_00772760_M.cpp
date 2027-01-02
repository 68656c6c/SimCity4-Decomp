#include "SC4MessageIDs.h"
struct G224B_N_00772760 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void Reg(void*, unsigned); virtual void Unreg(void*, unsigned); };
extern G224B_N_00772760 *DAT_00b43ccc;
struct G224B_S_00772760 {
    char unknown_0x00[0xd]; bool on;
    void F(bool reg);
};
#pragma code_seg(".text$00772760")
void G224B_S_00772760::F(bool reg)
{
    G224B_N_00772760 *n = DAT_00b43ccc;
    if (reg) {
        if (!on) {
            on = true;
            if (n) {
                n->Reg(this, kSC4MessageAdvisors_AdviceRemoved);
                n->Reg(this, kSC4MessageAdvisors_AdviceRemovedAll);
                n->Reg(this, kSC4MessageAdvisors_AdviceAdded);
                n->Reg(this, kSC4MessageAdviseList_RemoveCommand);
            }
        }
    } else if (on) {
        on = false;
        if (n) {
            n->Unreg(this, kSC4MessageAdvisors_AdviceRemoved);
            n->Unreg(this, kSC4MessageAdvisors_AdviceRemovedAll);
            n->Unreg(this, kSC4MessageAdvisors_AdviceAdded);
            n->Unreg(this, kSC4MessageAdviseList_RemoveCommand);
        }
    }
}
#pragma code_seg()
