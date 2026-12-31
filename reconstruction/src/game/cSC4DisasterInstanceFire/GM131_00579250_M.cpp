#include "cRZTimer.h"
struct A131_00579250 { int Rnd_009136B1(int n); };
struct O131_00579250 { char unknown_0x00[0x50]; unsigned cnt; void Set_0046FE00(int v); };
struct cSC4DisasterInstanceFire_00579250 {
  char unknown_0x00[0x18]; A131_00579250 a; char unknown_0x19[0x30-0x18-1]; cRZTimer b;
  bool ExtinguishFire(O131_00579250 *o);
};
#pragma code_seg(".text$00579250")
bool cSC4DisasterInstanceFire_00579250::ExtinguishFire(O131_00579250 *o) {
  if (o) {
    if (!(o->cnt > 0)) {
      o->Set_0046FE00(a.Rnd_009136B1(4000) + b.GetElapsedTime());
    }
    return true;
  }
  return false;
}
#pragma code_seg()
