#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cIGZString.h"
#include "cRZString.h"
struct G991_SL_0043AFF0 : cRZString {
    G991_SL_0043AFF0(unsigned, const char*, int);
    int extra[3];
};
extern const char* g991_names_0043AFF0[12];
#pragma code_seg(".text$0043AFF0")
unsigned char G991_Zodiac_0043AFF0(cRZString* name)
{
    for (int i = 0; i < 12; i++) {
        G991_SL_0043AFF0 s(0x6a231eaa, g991_names_0043AFF0[i], 1);
        s.MakeLower();
        const std::string *p = name;
        if (*p == s)
            return (unsigned char)i;
    }
    cRZString m;
    m.Sprintf("Unknown zodiac symbol \"%s\" encountered during import!\n\n", name->ToChar());
    return 0;
}
#pragma code_seg()
