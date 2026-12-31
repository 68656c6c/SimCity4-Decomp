#include "RZNodePool.h"
extern cPoolPages DAT_00b0a914;
struct G275X_005F04D0 {
  int v;
  void Base_005EFEF0();
  void *Del(unsigned f);
};
#pragma code_seg(".text$005F04D0")
void *G275X_005F04D0::Del(unsigned f)
{
    Base_005EFEF0();
    if (f & 1) {
        if (this) {
            FreePoolBlock<0x4000, 0x4000005a>(DAT_00b0a914, this);
        }
    }
    return this;
}
#pragma code_seg()
