#include "RZNodePool.h"
extern cPoolPages DAT_00b0a96c;
struct G275X_005F5D20 {
  int v;
  void Base_005F5D80();
  void *Del(unsigned f);
};
#pragma code_seg(".text$005F5D20")
void *G275X_005F5D20::Del(unsigned f)
{
    Base_005F5D80();
    if (f & 1) {
        if (this) {
            FreePoolBlock<0x10000, 0x40000022>(DAT_00b0a96c, this);
        }
    }
    return this;
}
#pragma code_seg()
