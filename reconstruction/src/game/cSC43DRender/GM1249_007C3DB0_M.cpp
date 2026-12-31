//@@block 007C3DB0
#include "RZNodePool.h"
extern cPoolPages gm1249_DAT_00b0dc30;
extern char gm1249_VT_00abaa38;
struct gm1249X_007C3DB0 {
    void *vt;
    void *Del(unsigned char f);
};
#pragma code_seg(".text$007C3DB0")
void *gm1249X_007C3DB0::Del(unsigned char f)
{
    vt = &gm1249_VT_00abaa38;
    if (f & 1) {
        FreePoolBlock<0x1000, 0x4000003a>(gm1249_DAT_00b0dc30, this);
    }
    return this;
}
#pragma code_seg()



