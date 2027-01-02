#include "SC4MessageIDs.h"
struct G138R_004B8550 { virtual void v0(); virtual void v1(); virtual void Release(); };
struct G138M_004B8550 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
 virtual void Rm(void *key, unsigned id); };
extern G138M_004B8550 *DAT_00b43ccc;
struct cSC4ViewInputControlCitySituations_004B8550 {
  int vp; char on; char unknown_0x05[0x23]; int f28; G138R_004B8550 *p2c; G138R_004B8550 *p30;
  void F005fafd0();
  bool Shutdown();
};
#pragma code_seg(".text$004B8550")
bool cSC4ViewInputControlCitySituations_004B8550::Shutdown()
{
    if (on) {
        if (DAT_00b43ccc)
            DAT_00b43ccc->Rm(&f28, kSC4MessageViewZRChange3);
        if (p2c) { G138R_004B8550 *t = p2c; p2c = 0; t->Release(); }
        if (p30) { G138R_004B8550 *t = p30; p30 = 0; t->Release(); }
        F005fafd0();
    }
    return true;
}
#pragma code_seg()
