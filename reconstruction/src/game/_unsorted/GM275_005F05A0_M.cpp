#include "RZNodePool.h"
extern cPoolPages DAT_00b0a8fc;
struct G275X_005F05A0 {
  int v;
  void Base_005F0340();
  void *Del(unsigned f);
};
#pragma code_seg(".text$005F05A0")
void *G275X_005F05A0::Del(unsigned f)
{
    Base_005F0340();
    if (f & 1) {
        if (this) {
            FreePoolBlock<0x4000, 0x40000052>(DAT_00b0a8fc, this);
        }
    }
    return this;
}
#pragma code_seg()
