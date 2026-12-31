//@@block 005D6500
#include "RZNodePool.h"
extern cPoolPages DAT_00b0a830;
extern char PTR_FUN_00aa29a0[], PTR_FUN_00aa2918[], PTR_FUN_00aa28fc[], PTR_FUN_00aa2898[], PTR_FUN_00aa2880[];
struct gm1255_H_5D6500 { void F_005E8C40(); };
struct gm1255_X_5D6500 {
    void *p[0x9];
    void *Del(unsigned f);
};
#pragma code_seg(".text$005D6500")
void *gm1255_X_5D6500::Del(unsigned f)
{
    void * *vp = p;
    vp[0] = PTR_FUN_00aa29a0;
    vp[1] = PTR_FUN_00aa2918;
    vp[2] = PTR_FUN_00aa28fc;
    vp[3] = PTR_FUN_00aa2898;
    vp[8] = PTR_FUN_00aa2880;
    ((gm1255_H_5D6500 *)&p[1])->F_005E8C40();
    if (f & 1) {
        FreePoolBlock<0x2000, 0x40000042>(DAT_00b0a830, this);
    }
    return this;
}
#pragma code_seg()



// submitted: ploppable-llama; model claude-opus-5-5
// replaces: src/game/_unsorted/GM1255_005D6500_M.cpp
