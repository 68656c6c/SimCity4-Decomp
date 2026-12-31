#include "gzcom.h"

struct cThing_00447E30
{
    uint8_t pad0[0x28];
    uint32_t count;
    uint32_t Inc();
};

#pragma code_seg(".text$00447E30")
uint32_t cThing_00447E30::Inc()
{
    return ++count;
}
#pragma code_seg()
