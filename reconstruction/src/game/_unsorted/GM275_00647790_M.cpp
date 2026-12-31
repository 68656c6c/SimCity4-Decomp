#include "RZNodePool.h"
extern cPoolPages DAT_00b0b570;
struct G275X_00647790 {
  int v;
  void Base_00647260();
  void *Del(unsigned f);
};
#pragma code_seg(".text$00647790")
void *G275X_00647790::Del(unsigned f)
{
    Base_00647260();
    if (f & 1) {
        if (this) {
            FreePoolBlock<0x8000, 0x40000033>(DAT_00b0b570, this);
        }
    }
    return this;
}
#pragma code_seg()
