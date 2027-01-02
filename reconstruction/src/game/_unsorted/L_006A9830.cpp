#include "gzcom.h"

struct cThing_006A9830_006A9830
{
    uint8_t pad0[0x50];
    uint32_t count;

    uint32_t AddRef();
};

#pragma code_seg(".text$006A9830")
uint32_t cThing_006A9830_006A9830::AddRef()
{
    return ++count;
}
#pragma code_seg()
