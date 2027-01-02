#include "gzcom.h"

struct cThing_005E0640
{
    uint8_t pad0[0x50];
    uint8_t value;
    void SetUsage(uint8_t v);
};

#pragma code_seg(".text$005E0640")
void cThing_005E0640::SetUsage(uint8_t v)
{
    value = v;
}
#pragma code_seg()
