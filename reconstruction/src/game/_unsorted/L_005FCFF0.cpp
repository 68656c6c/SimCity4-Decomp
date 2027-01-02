#include "gzcom.h"

struct cThing_005FCFF0
{
    uint8_t pad0[0x10];
    uint16_t counter;

    uint32_t AddRef();
};

#pragma code_seg(".text$005FCFF0")
uint32_t cThing_005FCFF0::AddRef()
{
    ++counter;
    return counter;
}
#pragma code_seg()
