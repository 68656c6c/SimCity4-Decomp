#include "RZNodePool.h"
extern cPoolPages DAT_00b0a884;
struct G275X_005E01A0 {
  int v;
  void Base_005DEAB0();
  void *Del(unsigned f);
};
#pragma code_seg(".text$005E01A0")
void *G275X_005E01A0::Del(unsigned f)
{
    Base_005DEAB0();
    if (f & 1) {
        if (this) {
            FreePoolBlock<0x4000, 0x40000033>(DAT_00b0a884, this);
        }
    }
    return this;
}
#pragma code_seg()
