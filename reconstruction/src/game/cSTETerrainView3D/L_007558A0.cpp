#include "gzcom.h"

struct cThing_007558A0
{
    uint8_t pad0[0x6c];
    uint32_t data[1];

    uint32_t GetOverlayManager(uint32_t index);
};

#pragma code_seg(".text$007558A0")
uint32_t cThing_007558A0::GetOverlayManager(uint32_t index)
{
    return data[index];
}
#pragma code_seg()
