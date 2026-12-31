//@@block 005FE980
#include "RZNodePool.h"
extern cPoolPages DAT_00b0a9e8;
extern char PTR_FUN_00aa6988;
extern char PTR_FUN_00aa6788;
struct gm1252_M5FE980 { void D_00915EB5(); };
struct gm1252_X5FE980 {
  int v;
  void *Del(unsigned f);
};
#pragma code_seg(".text$005FE980")
void *gm1252_X5FE980::Del(unsigned f)
{
    *(void **)this = &PTR_FUN_00aa6988;
    *(void **)((char *)this + 4) = &PTR_FUN_00aa6788;
    ((gm1252_M5FE980 *)((char *)this + 4))->D_00915EB5();
    if (f & 1) {
        FreePoolBlock<0x800, 0x40000036>(DAT_00b0a9e8, this);
    }
    return this;
}
#pragma code_seg()




