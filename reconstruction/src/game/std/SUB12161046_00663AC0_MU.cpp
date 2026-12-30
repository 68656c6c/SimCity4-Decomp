#include <string>
#include "cRZString.h"
struct Cmp_663a_00663AC0 { int k; };
void __cdecl FUN_006639a0_00663AC0(cRZString *first, cRZString *i, cRZString val, Cmp_663a_00663AC0 comp); // 0x6639A0
//<<
#pragma code_seg(".text$00663AC0")
void __cdecl FUN_00663ac0_00663AC0(cRZString *first, cRZString *last, Cmp_663a_00663AC0 comp)
{
    if (first == last)
        return;
    for (cRZString *i = first + 1; i != last; ++i)
        FUN_006639a0_00663AC0(first, i, *i, comp);
}
#pragma code_seg()
//>>
// submitted: ploppable-llama; model claude-opus-5-5
