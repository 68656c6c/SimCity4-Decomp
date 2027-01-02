#include "gzcom.h"

struct cThing_004ABC50
{
    uint8_t pad0[0x168];
    uint8_t field;

    void SetEstablished(uint8_t v);
};

#pragma code_seg(".text$004ABC50")
void cThing_004ABC50::SetEstablished(uint8_t v)
{
    field = v;
}
#pragma code_seg()
