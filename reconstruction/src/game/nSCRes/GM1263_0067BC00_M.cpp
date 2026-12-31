#include "cParseError.h"
struct G139S_0067BC00 { int p0; char *b; char *e; int size() { return e - b; } };
float __cdecl F67bb20_0067BC00(char *s, char **end);
#pragma code_seg(".text$0067BC00")
int __cdecl ParseInt_0067BC00(G139S_0067BC00 *s)
{
    G139S_0067BC00 * c_38 = *(G139S_0067BC00 * volatile*)&s;
    G139S_0067BC00 *t = c_38;
    char *b = c_38->b;
    float v = F67bb20_0067BC00(b, (char **)&s);
    float r = v + 12582912.0f;
    if (t->size() + b != (char *)s)
    {
        throw nSCRes::cParseError("Bad integer");
    }
    return *(int *)&r - 0x4b400000;
}
#pragma code_seg()
