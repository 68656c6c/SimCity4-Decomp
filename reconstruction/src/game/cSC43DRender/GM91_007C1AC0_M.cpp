#include "cIGZGDriver.h"
extern cIGZGDriver *DAT_00b4e1ec;
struct G91Sub_007C1AC0 { void Fn_007D2750(); };
struct G91_007C1AC0 { char unknown_0x00[0x98]; float cam[16]; char unknown_0xd8[4]; int state; char unknown_0xe0[0x11c - 0xdc - 4]; G91Sub_007C1AC0 *sub; void SetUICameraView(); };
#pragma code_seg(".text$007C1AC0")
void G91_007C1AC0::SetUICameraView()
{
    if (state != 3) {
        DAT_00b4e1ec->MatrixMode(1);
        DAT_00b4e1ec->LoadMatrix(cam);
        DAT_00b4e1ec->MatrixMode(0);
        DAT_00b4e1ec->LoadIdentity();
        sub->Fn_007D2750();
        state = 3;
    }
}
#pragma code_seg()
