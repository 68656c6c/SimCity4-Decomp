#include "cIGZGDriver.h"
#include "cIGZGBufferRegionExtension.h"
struct G119_X_007C3BE0 { char p[0xc]; G119_X_007C3BE0 *q; char pad_0x10[0x3dc - 0x10]; bool f3dc; };
struct G119_Y_007C3BE0 { int pad[3]; G119_X_007C3BE0 *x; };
struct G119_O_007C3BE0 { void F_007FF070(float f); };
extern cIGZGBufferRegionExtension *DAT_00b4e1f0;
extern cIGZGDriver *DAT_00b4e1ec;
extern G119_Y_007C3BE0 *DAT_00b43cc4;
void StaticSetGDriver(cIGZGDriver *driver);
struct G119_D_007C3BE0 {
    char p[0x63]; bool f63; bool f64; char pad_0x65[0x88 - 0x65]; G119_O_007C3BE0 *f88;
    void SetGDriver(cIGZGDriver *driver);
};
#pragma code_seg(".text$007C3BE0")
void G119_D_007C3BE0::SetGDriver(cIGZGDriver *driver)
{
    sGDMode mode;
    StaticSetGDriver(driver);
    if (DAT_00b4e1f0) {
        f63 = DAT_00b4e1f0->CanDoPartialRegionWrites();
        f64 = f63 && !DAT_00b43cc4->x->f3dc;
    }
    if (f88) {
        DAT_00b4e1ec->GetVideoModeInfo(mode);
        f88->F_007FF070(65536.0f);
    }
}
#pragma code_seg()
