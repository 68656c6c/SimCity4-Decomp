#include <string>
#include <vector>
#include <algorithm>
#include <ctype.h>
#include "cParseError.h"
struct __declspec(novtable) G1778I_0059F890_0059F890 { virtual void q(); };
struct G1778Arg_0059F890_0059F890 : G1778I_0059F890_0059F890, std::string { int rc; };
unsigned __cdecl ParseUint_0067BC70_0059F890(const G1778Arg_0059F890_0059F890 *a);
struct G1778Tab_0059F890_0059F890 { unsigned &FUN_0059f980(const std::string &k); };
struct G1778Obj_0059F890_0059F890 { char unknown_0x00[0xac]; G1778Tab_0059F890_0059F890 tab; };
#pragma code_seg(".text$0059F890")
void __stdcall F0059F890_0059F890(std::vector<G1778Arg_0059F890_0059F890> *args, G1778Obj_0059F890_0059F890 *o)
{
    if (args->size() != 3) {
        throw nSCRes::cParseError("Wrong number of arguments");
    }
    std::string s((*args)[1]);
    char *e = s.end();
    for (char *p = s.begin(); p != e; ++p)
        *p = (char)tolower(*p);
    o->tab.FUN_0059f980(s) = ParseUint_0067BC70_0059F890(&(*args)[2]);
}
#pragma code_seg()
