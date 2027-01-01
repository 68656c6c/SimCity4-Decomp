#include "cSC4View3DWin.h"

struct G306X_007E5FB0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual int v8(int a); virtual void v9(); virtual void va(); virtual void vb(); virtual void vc(); virtual void vd(); virtual void ve();
  virtual void vf(int a); virtual void v10(); virtual void v11(); virtual G306X_007E5FB0 *v12(int a); };
G306X_007E5FB0 *FUN_00602160();

#pragma code_seg(".text$007E5FB0")
bool cSC4View3DWin::ToggleContourDisplay()
{
    contourDisplay = !contourDisplay;
    G306X_007E5FB0 *o = FUN_00602160();
    if (o) {
        G306X_007E5FB0 *p = o->v12(0);
        if (contourDisplay) {
            if (contourDisplayHandle == -1) contourDisplayHandle = p->v8(0x7f94205);
        } else if (contourDisplayHandle != -1) {
            p->vf(contourDisplayHandle);
            contourDisplayHandle = -1;
        }
    }
    return contourDisplay;
}
#pragma code_seg()
