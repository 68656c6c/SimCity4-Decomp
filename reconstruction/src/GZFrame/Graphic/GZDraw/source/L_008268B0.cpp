#include "gzcom.h"

struct cThing_008268B0
{
    uint8_t pad0[0x38];
    uint16_t field;

    bool IsLocked();
};

#pragma code_seg(".text$008268B0")
bool cThing_008268B0::IsLocked()
{
    return field != 0;
}
#pragma code_seg()
