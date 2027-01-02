#include "gzcom.h"

struct cThing_00664630
{
    uint8_t pad0[0xdc];
    uint8_t field;

    void SetReadOnly(uint8_t v);
};

#pragma code_seg(".text$00664630")
void cThing_00664630::SetReadOnly(uint8_t v)
{
    field = v;
}
#pragma code_seg()
