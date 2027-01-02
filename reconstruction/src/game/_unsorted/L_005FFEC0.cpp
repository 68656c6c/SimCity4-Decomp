#include "gzcom.h"

struct cThing_005FFEC0
{
    uint8_t pad0[0x2c];
    uint8_t field;
    void SetHTMLCleanMode(uint8_t value);
};

#pragma code_seg(".text$005FFEC0")
void cThing_005FFEC0::SetHTMLCleanMode(uint8_t value)
{
    field = value;
}
#pragma code_seg()
