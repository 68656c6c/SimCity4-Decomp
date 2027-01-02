#include "gzcom.h"

struct cThing_0079B740
{
    uint8_t pad0[0x40];
    uint8_t value;

    void SetEnabled(uint8_t v);
};

#pragma code_seg(".text$0079B740")
void cThing_0079B740::SetEnabled(uint8_t v)
{
    value = v;
}
#pragma code_seg()
