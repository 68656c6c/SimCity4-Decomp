//@@block 0063C7A0
#define class class __declspec(novtable)
#include "cIGZString.h"
#undef class
#include "cRZString.h"
extern const char *g_NetworkNames_aa845c_0063C7A0[13];
#pragma code_seg(".text$0063C7A0")
int NetworkNameToID_0063C7A0(const cIGZString &name)
{
    for (int i = 0; i < 13; i++) {
        if (name.IsEqual(cRZString(g_NetworkNames_aa845c_0063C7A0[i]), false))
            return i;
    }
    return -1;
}
#pragma code_seg()




