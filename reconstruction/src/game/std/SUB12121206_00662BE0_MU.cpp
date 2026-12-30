#include "cRZString.h"
#pragma code_seg(".text$00662BE0")
void __cdecl SwapStrings_00662BE0(cRZString* a, cRZString* b)
{
    cRZString tmp(*a);
    *a = *b;
    *b = tmp;
}
#pragma code_seg()
// submitted: noratheexplora; model claude
