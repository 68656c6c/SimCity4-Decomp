#include "cIGZBuffer.h"
#include "cIGZGDriver.h"
extern cIGZGDriver *DAT_00b4e1ec;
void ReleaseCurrentTexture(cIGZGDriver *driver, int texture);   // 0x00604690
char SetupTexture(cIGZBuffer *buffer, cIGZGDriver *driver, int *texture, int, int, int, int);   // 0x006046D0
struct G225_007C2610 {
    char unknown_0x00[0x50];
    cIGZBuffer *o50;
    int f54, f58, f5c;
    char f60;
    bool SetBackgroundPicture(cIGZBuffer *p, char flag);
};
#pragma code_seg(".text$007C2610")
bool G225_007C2610::SetBackgroundPicture(cIGZBuffer *p, char flag)
{
    bool r = true;
    cIGZBuffer *old = o50;
    f60 = flag;
    if (p != old) {
        if (old) { old->Release(); o50 = 0; }
        if (p) p->AddRef();
        if (f54) {
            if (DAT_00b4e1ec) ReleaseCurrentTexture(DAT_00b4e1ec, f54);
            f54 = 0;
        }
        if (p) {
            if (DAT_00b4e1ec && SetupTexture(p, DAT_00b4e1ec, &f54, 0, 0, 0, 0)) {
                o50 = p;
                f58 = p->Width();
                f5c = p->Height();
            } else r = false;
        }
    }
    return r;
}
#pragma code_seg()
