#include "RZNodePool.h"
extern cPoolPages DAT_00b0c0c8;
struct G275X_0064E380 {
  int v;
  void Base_0064DFC0();
  void *Del(unsigned f);
};
#pragma code_seg(".text$0064E380")
void *G275X_0064E380::Del(unsigned f)
{
    Base_0064DFC0();
    if (f & 1) {
        if (this) {
            FreePoolBlock<0x8000, 0x40000054>(DAT_00b0c0c8, this);
        }
    }
    return this;
}
#pragma code_seg()
