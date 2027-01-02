#include "gzcom.h"

struct cThing_0062C910
{
    uint8_t pad0[0x358];
    uint32_t *field;

    uint32_t ViewInputControlId();
};

#pragma code_seg(".text$0062C910")
uint32_t cThing_0062C910::ViewInputControlId()
{
    return field[2];
}
#pragma code_seg()
