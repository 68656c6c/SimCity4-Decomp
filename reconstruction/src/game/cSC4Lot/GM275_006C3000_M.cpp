#include "RZNodePool.h"
extern cPoolPages DAT_00b0d3ac;
struct G275X_006C3000 {
  int v;
  void Base_006C25D0();
  void *Del(unsigned f);
};
#pragma code_seg(".text$006C3000")
void *G275X_006C3000::Del(unsigned f)
{
    Base_006C25D0();
    if (f & 1) {
        if (this) {
            FreePoolBlock<0x4000, 0x40000057>(DAT_00b0d3ac, this);
        }
    }
    return this;
}
#pragma code_seg()
