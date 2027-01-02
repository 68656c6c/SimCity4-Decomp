#include "SC4MessageIDs.h"
struct G181_005819A0_S_005819A0 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14();
  virtual void Sub(void* p, unsigned id); };
extern G181_005819A0_S_005819A0* DAT_00b43ccc;
struct G181_005819A0 {
  char unknown_0x00[4];
  int f4;
  char unknown_0x08[0x18];
  char f20;
  char unknown_0x21[2];
  char f23;
  void M(int unused);
};
#pragma code_seg(".text$005819A0")
void G181_005819A0::M(int unused)
{
  if (f20) {
    bool b = f23 != 0;
    f20 = 0;
    if (b) {
      DAT_00b43ccc->Sub(&f4, kSC4MessageViewTChange2);
      f23 = 0;
    }
  }
}
#pragma code_seg()
