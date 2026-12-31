#include "RZNodePool.h"
extern cPoolPages DAT_00b07fc8;
extern char PTR_FUN_00a88608[], PTR_FUN_00a88580[], PTR_FUN_00a88564[], PTR_FUN_00a88500[], PTR_FUN_00a884e8[];
struct G319H_00472D30 { void F5E8C40(); };
struct G319Q_00472D30 { void F472C70(); };
struct G319X_00472D30 {
  void *p[0x16];
  void *Del(unsigned f);
};
#pragma code_seg(".text$00472D30")
void *G319X_00472D30::Del(unsigned f)
{
    p[0] = PTR_FUN_00a88608;
    p[1] = PTR_FUN_00a88580;
    p[2] = PTR_FUN_00a88564;
    p[3] = PTR_FUN_00a88500;
    p[8] = PTR_FUN_00a884e8;
    if (p[0x15]) {
        ((G319Q_00472D30 *)p[0x15])->F472C70();
        p[0x15] = 0;
    }
    ((G319H_00472D30 *)&p[1])->F5E8C40();
    if (f & 1) {
        FreePoolBlock<0x2000, 0x40000042>(DAT_00b07fc8, this);
    }
    return this;
}
#pragma code_seg()
