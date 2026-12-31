#include "cIGZGDriver.h"
struct G153R_007CA9C0 { int l, t, r, b; };
struct G153Ctx_007CA9C0 { char unknown_0x00[0x20]; int f20; };
struct G153Obj_007CA9C0 { void F007ff0b0(); };
extern char DAT_00b0dc19;
extern cIGZGDriver *DAT_00b4e1ec;
struct G153_007CA9C0 {
    char unknown_0x00[0x65];
    char f65;
    char pad_0x66[0x88 - 0x66];
    G153Obj_007CA9C0 *f88;
    char pad_0x8c[0xd8 - 0x8c];
    G153Obj_007CA9C0 *fd8;
    int fdc;
    char pad_0xe0[0x11c - 0xe0];
    G153Ctx_007CA9C0 *f11c;
    void F007c94c0(G153R_007CA9C0 *r);
    char F007c2960(int a, int b, int c, int d);
    void DoPartialViewUpdate(G153R_007CA9C0 *r, int v);
};
#pragma code_seg(".text$007CA9C0")
void G153_007CA9C0::DoPartialViewUpdate(G153R_007CA9C0 *r, int v)
{
    if (DAT_00b0dc19 && r->r > r->l && r->b > r->t) {
        f11c->f20 = v;
        F007c94c0(r);
        DAT_00b4e1ec->SetViewport();
        f88->F007ff0b0();
        fd8->F007ff0b0();
        fdc = 0;
        if (f65)
            f65 = F007c2960(r->l, r->t, r->r - r->l, r->b - r->t);
        f11c->f20 = 0;
    }
}
#pragma code_seg()
