#include "cIGZGDriver.h"
#include "cIGZGBufferRegionExtension.h"
extern cIGZGBufferRegionExtension *DAT_00b4e1f0;
extern cIGZGDriver *DAT_00b4e1ec;
extern uint32_t DAT_00b4e1e4;   // color region
extern uint32_t DAT_00b4e1e8;   // depth region
bool FUN_007c27a0_007C27A0();
#pragma code_seg(".text$007C27A0")
bool FUN_007c27a0_007C27A0()
{
    if (DAT_00b4e1f0) {
        if (!DAT_00b4e1e4) DAT_00b4e1e4 = DAT_00b4e1f0->NewBufferRegion(0);
        if (!DAT_00b4e1e8) DAT_00b4e1e8 = DAT_00b4e1f0->NewBufferRegion(1);
        if (DAT_00b4e1e4 && DAT_00b4e1e8) goto body;
        if (DAT_00b4e1e4) { DAT_00b4e1f0->DeleteBufferRegion(DAT_00b4e1e4); DAT_00b4e1e4 = 0; }
        if (DAT_00b4e1e8) { DAT_00b4e1f0->DeleteBufferRegion(DAT_00b4e1e8); DAT_00b4e1e8 = 0; }
        if (DAT_00b4e1e4) {
            body:
            int32_t viewport[4];   // left, top, right, bottom
            DAT_00b4e1ec->GetViewport(viewport);
            int w = viewport[2] - viewport[0];
            int h = viewport[3] - viewport[1];
            bool ok = DAT_00b4e1f0->ReadBufferRegion(DAT_00b4e1e4, 0, 0, w, h, 0, 0);
            if (ok) ok = DAT_00b4e1f0->DrawBufferRegion(DAT_00b4e1e4, 0, 0, w, h, 0, 0);
            if (ok) ok = DAT_00b4e1f0->ReadBufferRegion(DAT_00b4e1e8, 0, 0, w, h, 0, 0);
            if (ok) ok = DAT_00b4e1f0->DrawBufferRegion(DAT_00b4e1e8, 0, 0, w, h, 0, 0);
            if (!ok) {
                DAT_00b4e1f0->DeleteBufferRegion(DAT_00b4e1e4); DAT_00b4e1e4 = 0;
                DAT_00b4e1f0->DeleteBufferRegion(DAT_00b4e1e8); DAT_00b4e1e8 = 0;
            }
        }
    }
    return DAT_00b4e1e4 != 0;
}
