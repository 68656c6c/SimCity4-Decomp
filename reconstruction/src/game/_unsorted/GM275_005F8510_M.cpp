#include "RZNodePool.h"
extern cPoolPages DAT_00b0a9b8;
struct G275X_005F8510 {
  int v;
  void Base_005F8570();
  void *Del(unsigned f);
};
#pragma code_seg(".text$005F8510")
void *G275X_005F8510::Del(unsigned f)
{
    Base_005F8570();
    if (f & 1) {
        if (this) {
            FreePoolBlock<0x4000, 0x40000041>(DAT_00b0a9b8, this);
        }
    }
    return this;
}
#pragma code_seg()
