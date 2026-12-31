#include "RZNodePool.h"
extern cPoolPages DAT_00b0a908;
struct G275X_005EFCC0 {
  int v;
  void Base_005EFB20();
  void *Del(unsigned f);
};
#pragma code_seg(".text$005EFCC0")
void *G275X_005EFCC0::Del(unsigned f)
{
    Base_005EFB20();
    if (f & 1) {
        if (this) {
            FreePoolBlock<0x4000, 0x40000038>(DAT_00b0a908, this);
        }
    }
    return this;
}
#pragma code_seg()
