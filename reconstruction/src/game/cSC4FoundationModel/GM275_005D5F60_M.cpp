#include "RZNodePool.h"
extern cPoolPages DAT_00b0a824;
struct G275X_005D5F60 {
  int v;
  void Base_005D5300();
  void *Del(unsigned f);
};
#pragma code_seg(".text$005D5F60")
void *G275X_005D5F60::Del(unsigned f)
{
    Base_005D5300();
    if (f & 1) {
        if (this) {
            FreePoolBlock<0x10000, 0x4000004d>(DAT_00b0a824, this);
        }
    }
    return this;
}
#pragma code_seg()
