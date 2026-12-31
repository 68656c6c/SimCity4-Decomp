#include "cIGZGBufferRegionExtension.h"
extern cIGZGBufferRegionExtension *DAT_00b4e1f0;
extern uint32_t DAT_00b4e1e4;   // color region
extern uint32_t DAT_00b4e1e8;   // depth region
#pragma code_seg(".text$007C2910")
bool __cdecl G124Destroy_007C2910()
{
    if (DAT_00b4e1f0) {
        if (DAT_00b4e1e4) {
            DAT_00b4e1f0->DeleteBufferRegion(DAT_00b4e1e4);
            DAT_00b4e1e4 = 0;
        }
        if (DAT_00b4e1e8) {
            DAT_00b4e1f0->DeleteBufferRegion(DAT_00b4e1e8);
            DAT_00b4e1e8 = 0;
        }
        return true;
    }
    return false;
}
#pragma code_seg()
