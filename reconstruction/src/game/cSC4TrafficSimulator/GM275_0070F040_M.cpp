#include "RZNodePool.h"
extern cPoolPages DAT_00b0d484;
struct G275X_0070F040 {
  int v;
  void *Del(unsigned f);
};
#pragma code_seg(".text$0070F040")
void *G275X_0070F040::Del(unsigned f)
{
    if (f & 1) {
        if (this) {
            FreePoolBlock<0x800, 0x4000003f>(DAT_00b0d484, this);
        }
    }
    return this;
}
#pragma code_seg()
