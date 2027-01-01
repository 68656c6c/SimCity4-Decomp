#include "cIGZGDriver.h"
#include "cIGZGBufferRegionExtension.h"
extern char DAT_00b4e1e0;
extern cIGZGDriver *DAT_00b4e1ec;
extern cIGZGBufferRegionExtension *DAT_00b4e1f0;
extern cIGZGSnapshotExtension *DAT_00b4e1f4;
void G143S_007C2910();
#pragma code_seg(".text$007C3090")
bool G143X_007C3090()
{
    if (DAT_00b4e1e0) {
        DAT_00b4e1e0 = 0;
        if (DAT_00b4e1ec) {
            G143S_007C2910();
            DAT_00b4e1ec->Release();
            DAT_00b4e1ec = 0;
        }
        if (DAT_00b4e1f0) {
            DAT_00b4e1f0->Release();
            DAT_00b4e1f0 = 0;
        }
        if (DAT_00b4e1f4) {
            DAT_00b4e1f4->Release();
            DAT_00b4e1f4 = 0;
        }
    }
    return true;
}
#pragma code_seg()
