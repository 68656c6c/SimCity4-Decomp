#include "RZNodePool.h"
extern cPoolPages DAT_00b0a8f0;
struct G275X_005EF1C0 {
  int v;
  void Base_005ED500();
  void *Del(unsigned f);
};
#pragma code_seg(".text$005EF1C0")
void *G275X_005EF1C0::Del(unsigned f)
{
    Base_005ED500();
    if (f & 1) {
        if (this) {
            FreePoolBlock<0x4000, 0x4000004c>(DAT_00b0a8f0, this);
        }
    }
    return this;
}
#pragma code_seg()
