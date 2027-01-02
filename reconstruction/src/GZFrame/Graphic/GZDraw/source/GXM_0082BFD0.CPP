#include "gzcom.h"

struct cThing_0082BFD0
{
    uint8_t pad0[0x78];
    uint32_t value;

    bool IsSuspended();
};

#pragma code_seg(".text$0082BFD0")
bool cThing_0082BFD0::IsSuspended()
{
    return (int32_t)value > 0;
}
#pragma code_seg()
