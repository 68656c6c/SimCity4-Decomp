#include "cIGZGBufferRegionExtension.h"
extern cIGZGBufferRegionExtension *DAT_00b4e1f0;
extern uint32_t DAT_00b4e1e4;   // color region
extern uint32_t DAT_00b4e1e8;   // depth region
#pragma code_seg(".text$007C2AC0")
bool __stdcall G142F_007C2AC0(int a, int b, int c, int d, int e, int f)
{
    bool r = false;
    if (DAT_00b4e1f0 && DAT_00b4e1e4 && DAT_00b4e1e8) {
        DAT_00b4e1f0->DrawBufferRegion(DAT_00b4e1e4, a, b, c, d, e, f);
        DAT_00b4e1f0->DrawBufferRegion(DAT_00b4e1e8, a, b, c, d, e, f);
        r = true;
    }
    return r;
}
#pragma code_seg()
