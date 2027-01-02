#include "SC4MessageIDs.h"
struct G93Svc_00544860 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
  virtual void Do(void *p, unsigned id); };
extern G93Svc_00544860 *DAT_00b43ccc;
struct G93Ped_00544860 {
  char unknown_0x00[0xc]; char a[0x28]; char on;
  void Sub();
  bool Shutdown();
};
#pragma code_seg(".text$00544860")
bool G93Ped_00544860::Shutdown()
{
  if (on) {
    if (DAT_00b43ccc) DAT_00b43ccc->Do(&a, kSC4MessageCrowdReactionEvent);
    Sub();
  }
  return true;
}
#pragma code_seg()
