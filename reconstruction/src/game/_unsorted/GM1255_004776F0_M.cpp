//@@block 004776F0
#include "RZNodePool.h"
extern cPoolPages DAT_00b09428;
extern char PTR_FUN_00a8ce28[], PTR_FUN_00a8cda0[], PTR_FUN_00a8cd84[], PTR_FUN_00a8cd20[], PTR_FUN_00a8cd08[];
struct gm1255_H_4776F0 { void F_005E8C40(); };
struct gm1255_X_4776F0 {
    void *p[0x9];
    void *Del(unsigned f);
};
#pragma code_seg(".text$004776F0")
void *gm1255_X_4776F0::Del(unsigned f)
{
    void * *vp = p;
    vp[0] = PTR_FUN_00a8ce28;
    vp[1] = PTR_FUN_00a8cda0;
    vp[2] = PTR_FUN_00a8cd84;
    vp[3] = PTR_FUN_00a8cd20;
    vp[8] = PTR_FUN_00a8cd08;
    ((gm1255_H_4776F0 *)&p[1])->F_005E8C40();
    if (f & 1) {
        FreePoolBlock<0x2000, 0x4000003a>(DAT_00b09428, this);
    }
    return this;
}
#pragma code_seg()



// submitted: ploppable-llama; model claude-opus-5-5
// replaces: src/game/_unsorted/GM1255_004776F0_M.cpp
