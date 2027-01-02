#include "gzcom.h"

#pragma code_seg(".text$00741FF0")
void __stdcall SetPlumbingInfoDisplayState(uint8_t v)
{
    *(uint8_t *)0xb4bc5c = v;
}
#pragma code_seg()
