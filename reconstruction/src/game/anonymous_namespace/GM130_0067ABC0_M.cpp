#include "cParseError.h"
extern "C" int __cdecl isspace_009EF696(int c);
#pragma code_seg(".text$0067ABC0")
void __cdecl EvalCharConst_0067ABC0(const char **pp, char want)
{
    while (isspace_009EF696(**pp))
        (*pp)++;
    if (**pp != want) {
        throw nSCRes::cParseError("Expected '%c'", want);
    }
    (*pp)++;
}
#pragma code_seg()
