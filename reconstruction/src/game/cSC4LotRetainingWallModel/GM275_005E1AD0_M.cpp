#include "RZNodePool.h"
extern cPoolPages DAT_00b0a898;
struct G275X_005E1AD0 {
  int v;
  void Base_005E1A60();
  void *Del(unsigned f);
};
#pragma code_seg(".text$005E1AD0")
void *G275X_005E1AD0::Del(unsigned f)
{
    Base_005E1A60();
    if (f & 1) {
        if (this) {
            FreePoolBlock<0x4000, 0x40000045>(DAT_00b0a898, this);
        }
    }
    return this;
}
#pragma code_seg()
