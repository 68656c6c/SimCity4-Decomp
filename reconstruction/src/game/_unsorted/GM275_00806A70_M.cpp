#include "RZNodePool.h"
extern cPoolPages DAT_00b0e388;
struct G275X_00806A70 {
  int v;
  void Base_00806640();
  void *Del(unsigned f);
};
#pragma code_seg(".text$00806A70")
void *G275X_00806A70::Del(unsigned f)
{
    Base_00806640();
    if (f & 1) {
        if (this) {
            FreePoolBlock<0x2000, 0x40000030>(DAT_00b0e388, this);
        }
    }
    return this;
}
#pragma code_seg()
