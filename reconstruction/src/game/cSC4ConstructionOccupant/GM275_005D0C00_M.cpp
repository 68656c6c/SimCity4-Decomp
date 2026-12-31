#include "RZNodePool.h"
extern cPoolPages DAT_00b0a808;
struct G275X_005D0C00 {
  int v;
  void Base_005D0C60();
  void *Del(unsigned f);
};
#pragma code_seg(".text$005D0C00")
void *G275X_005D0C00::Del(unsigned f)
{
    Base_005D0C60();
    if (f & 1) {
        if (this) {
            FreePoolBlock<0x8000, 0x4000003a>(DAT_00b0a808, this);
        }
    }
    return this;
}
#pragma code_seg()
