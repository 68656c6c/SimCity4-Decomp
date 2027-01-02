#include "gzcom.h"

struct cThing_00458A40
{
    uint8_t pad0[0x2e];
    bool flag;

    bool IsInitialized();
};

#pragma code_seg(".text$00458A40")
bool cThing_00458A40::IsInitialized()
{
    return flag & 1;
}
#pragma code_seg()
