#include <vector>
#include <string>
#include <ctype.h>
#include "cRZString.h"
#include "cParseError.h"
int __cdecl C3_FindSwitchIndex_0067A7D0(std::vector<cRZString> *t, const char *name);
extern std::string g_b479cc_0067A7D0;
#pragma code_seg(".text$0067A7D0")
bool FindSwitchArgumentIndices(std::vector<unsigned long> *out, std::vector<cRZString> *toks, const char *name, unsigned minCount)
{
    unsigned long i = C3_FindSwitchIndex_0067A7D0(toks, name);
    out->clear();
    if ((int)i < 0)
        return false;
    *(*toks)[i].begin() = '+';
    for (++i; i < toks->size(); ++i)
    {
        cRZString *s = &(*toks)[i];
        if (s->size() > 1)
        {
            if (g_b479cc_0067A7D0.find((*s)[0]) < g_b479cc_0067A7D0.size() && isalpha((*s)[1]))
                break;
        }
        out->push_back(i);
    }
    if (out->size() < minCount)
    {
        throw nSCRes::cParseError("Expecting at least %d arguments for -%s", minCount, name);
    }
    return true;
}
#pragma code_seg()
