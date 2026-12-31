#include "RZNodePool.h"
extern cPoolPages DAT_00b0b394;
struct G275X_0061C4C0 {
  int v;
  void Base_0061C170();
  void *Del(unsigned f);
};
#pragma code_seg(".text$0061C4C0")
void *G275X_0061C4C0::Del(unsigned f)
{
    Base_0061C170();
    if (f & 1) {
        if (this) {
            FreePoolBlock<0x8000, 0x4000003f>(DAT_00b0b394, this);
        }
    }
    return this;
}
#pragma code_seg()
