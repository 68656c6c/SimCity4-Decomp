//@@block 00458F80
#include "RZNodePool.h"
extern cPoolPages DAT_00b07f1c;
extern char PTR_FUN_00a872c0[], PTR_FUN_00a87238[], PTR_FUN_00a8721c[], PTR_FUN_00a871b8[], PTR_FUN_00a871a0[];
struct gm1255_H_458F80 { void F_005E8C40(); };
struct gm1255_X_458F80 {
    void *p[0x9];
    void *Del(unsigned f);
};
#pragma code_seg(".text$00458F80")
void *gm1255_X_458F80::Del(unsigned f)
{
    void * *vp = p;
    vp[0] = PTR_FUN_00a872c0;
    vp[1] = PTR_FUN_00a87238;
    vp[2] = PTR_FUN_00a8721c;
    vp[3] = PTR_FUN_00a871b8;
    vp[8] = PTR_FUN_00a871a0;
    ((gm1255_H_458F80 *)&p[1])->F_005E8C40();
    if (f & 1) {
        FreePoolBlock<0x2000, 0x40000042>(DAT_00b07f1c, this);
    }
    return this;
}
#pragma code_seg()



// submitted: ploppable-llama; model claude-opus-5-5
// replaces: src/game/_unsorted/GM1255_00458F80_M.cpp
