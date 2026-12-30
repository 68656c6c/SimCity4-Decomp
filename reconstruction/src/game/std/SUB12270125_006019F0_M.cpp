#define SC4_MODEL_RZSTRING_NV
#define SC4_MODEL_RZSTRING_INLINE_CTOR
#include <string>
#include "gzcom.h"

#include <map>
#include "cRZString.h"
extern "C" int __cdecl _strnicmp(const char *, const char *, size_t);
struct cRZStringLessNoCase {
    bool operator()(const cRZString& a, const cRZString& b) const   // 0x006000F0
    {
        size_t la = a.size();
        size_t lb = b.size();
        int r = _strnicmp(a.data(), b.data(), (std::min)(la, lb));
        if (r == 0)
            return la < lb;
        return r < 0;
    }
};
struct cSC4NameEntry { int id; int flags; };
typedef std::map<cRZString, cSC4NameEntry, cRZStringLessNoCase> NameMap;
template cSC4NameEntry& NameMap::operator[](const cRZString&);
// @place 006019F0 ??A?$map@VcRZString@@UcSC4NameEntry@@UcRZStringLessNoCase@@V?$allocator@U?$pair@$$CBVcRZString@@UcSC4NameEntry@@@_STL@@@_STL@@@_STL@@QAEAAUcSC4NameEntry@@ABVcRZString@@@Z
// submitted: noratheexplora; model Claude Opus 5.6
