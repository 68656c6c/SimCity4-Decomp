#include "gzcom.h"

struct cBase5FB_004BDF00
{
    uint8_t pad0[8];
    uint32_t field;
    uint32_t AddRef();
};

#pragma code_seg(".text$004BDF00")
uint32_t cBase5FB_004BDF00::AddRef()
{
    return ++field;
}
#pragma code_seg()
