//@@block 0064ABF0
#include "RZNodePool.h"
extern cPoolPages DAT_00b0c258;
extern char PTR_FUN_00aa9c80[], PTR_FUN_00aa9bf8[], PTR_FUN_00aa9bdc[], PTR_FUN_00aa9b78[], PTR_FUN_00aa9b60[];
struct gm1255_H_64ABF0 { void F_005E8C40(); };
struct gm1255_X_64ABF0 {
    void *p[0x9];
    void *Del(unsigned f);
};
#pragma code_seg(".text$0064ABF0")
void *gm1255_X_64ABF0::Del(unsigned f)
{
    void * *vp = p;
    vp[0] = PTR_FUN_00aa9c80;
    vp[1] = PTR_FUN_00aa9bf8;
    vp[2] = PTR_FUN_00aa9bdc;
    vp[3] = PTR_FUN_00aa9b78;
    vp[8] = PTR_FUN_00aa9b60;
    ((gm1255_H_64ABF0 *)&p[1])->F_005E8C40();
    if (f & 1) {
        FreePoolBlock<0x2000, 0x40000045>(DAT_00b0c258, this);
    }
    return this;
}
#pragma code_seg()



// submitted: ploppable-llama; model claude-opus-5-5
// replaces: src/game/cSC4PowerPoleOccupant/GM1255_0064ABF0_M.cpp
