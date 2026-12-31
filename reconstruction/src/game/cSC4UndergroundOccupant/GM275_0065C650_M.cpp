#include "RZNodePool.h"
extern cPoolPages DAT_00b0d008;
struct G275X_0065C650 {
  int v;
  void Base_0065C0C0();
  void *Del(unsigned f);
};
#pragma code_seg(".text$0065C650")
void *G275X_0065C650::Del(unsigned f)
{
    Base_0065C0C0();
    if (f & 1) {
        if (this) {
            FreePoolBlock<0x10000, 0x4000004d>(DAT_00b0d008, this);
        }
    }
    return this;
}
#pragma code_seg()
