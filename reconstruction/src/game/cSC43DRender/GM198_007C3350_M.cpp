#include "cIGZGDriver.h"
struct G198R_007C3350 { float a, b, c, d; };
struct G198Sub_007C3350 { void FUN_007d2760(int f); void FUN_007d2800(int f); };
extern cIGZGDriver *DAT_00b4e1ec;
struct cSC43DRender_007C3350 {
    char unknown_0x00[0x11c];
    G198Sub_007C3350 *s11c;
    char pad_0x120[0x1a8 - 0x120];
    float m1a8, m1ac, m1b0, m1b4;
    float m1b8;
    void ClearViewportWithSolidColor(const G198R_007C3350 *r, bool f, int u);
};
#pragma code_seg(".text$007C3350")
void cSC43DRender_007C3350::ClearViewportWithSolidColor(const G198R_007C3350 *r, bool f, int u)
{
    DAT_00b4e1ec->ClearColor(r->a, r->b, r->c, r->d);
    s11c->FUN_007d2760(1);
    if (f) {
        s11c->FUN_007d2800(1);
        DAT_00b4e1ec->ClearDepth(m1b8);
        DAT_00b4e1ec->Clear(0x5000);
    } else {
        DAT_00b4e1ec->Clear(0x4000);
    }
    DAT_00b4e1ec->ClearColor(m1a8, m1ac, m1b0, m1b4);
}
#pragma code_seg()
