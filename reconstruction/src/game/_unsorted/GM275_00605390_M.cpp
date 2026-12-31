#include "RZNodePool.h"
extern cPoolPages DAT_00b0b2d0;
struct G275X_00605390 {
  int v;
  void Base_006053F0();
  void *Del(unsigned f);
};
#pragma code_seg(".text$00605390")
void *G275X_00605390::Del(unsigned f)
{
    Base_006053F0();
    if (f & 1) {
        if (this) {
            FreePoolBlock<0x8000, 0x40000031>(DAT_00b0b2d0, this);
        }
    }
    return this;
}
#pragma code_seg()
