#include "gzcom.h"

struct cThing_0081F9A0
{
    uint8_t pad0[8];
    int32_t value;
    bool IsSocketCreated();
};

#pragma code_seg(".text$0081F9A0")
bool cThing_0081F9A0::IsSocketCreated()
{
    return value != -1;
}
#pragma code_seg()
