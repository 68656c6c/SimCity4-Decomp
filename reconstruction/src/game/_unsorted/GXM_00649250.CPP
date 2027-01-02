#include "gzcom.h"
struct cThing_00649250
{
    uint8_t pad0[0x118];
    uint8_t field;
    void SetPreview(uint8_t v);
};
#pragma code_seg(".text$00649250")
void cThing_00649250::SetPreview(uint8_t v)
{
    field = v;
}
#pragma code_seg()
