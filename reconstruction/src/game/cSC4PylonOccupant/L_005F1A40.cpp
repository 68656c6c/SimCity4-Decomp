#include "gzcom.h"

struct cThing_005F1A40
{
    uint8_t pad0[0x14c];
    uint16_t value;
    uint16_t GetCallNumber();
};

#pragma code_seg(".text$005F1A40")
uint16_t cThing_005F1A40::GetCallNumber()
{
    return value;
}
#pragma code_seg()
