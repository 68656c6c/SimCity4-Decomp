#include <string>
#include <vector>
#include <algorithm>
#include <ctype.h>
#include "cParseError.h"
struct __declspec(novtable) G1778I_0059FE50_0059FE50 { virtual void q(); };
struct G1778Arg_0059FE50_0059FE50 : G1778I_0059FE50_0059FE50, std::string { int rc; };
unsigned __cdecl ParseUint_0067BC70_0059FE50(const G1778Arg_0059FE50_0059FE50 *a);
struct G1778Tab_0059FE50_0059FE50 { unsigned &FUN_0059f980(const std::string &k); };
struct G1778Obj_0059FE50_0059FE50 { char unknown_0x00[0xb8]; G1778Tab_0059FE50_0059FE50 tab; };
#pragma code_seg(".text$0059FE50")
void __stdcall F0059FE50_0059FE50(std::vector<G1778Arg_0059FE50_0059FE50> *args, G1778Obj_0059FE50_0059FE50 *o)
{
    if (args->size() != 3) {
        throw nSCRes::cParseError("Wrong number of arguments");
    }
    std::string s((*args)[1]);
    char *e = s.end();
    for (char *p = s.begin(); p != e; ++p)
        *p = (char)tolower(*p);
    o->tab.FUN_0059f980(s) = ParseUint_0067BC70_0059FE50(&(*args)[2]);
}
#pragma code_seg()
