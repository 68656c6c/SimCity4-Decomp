// cRZString with the std::string base first: cl then runs the string copy ctor before the three vptr stores, as the original does (MSVC still puts the polymorphic base at offset 0).

#include <string.h>
#include <string>
#include "cRZString.h"
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }

#include <algorithm>
#include <functional>
// out of line in the game (0x00663130)
namespace _STL { template <> void __adjust_heap<cRZString *, int, cRZString, less<cRZString> >(cRZString *, int, int, cRZString, less<cRZString>); }
template void std::make_heap<cRZString *, std::less<cRZString> >(cRZString *, cRZString *, std::less<cRZString>);
// @place 00663710 ??$__make_heap@PAVcRZString@@U?$less@VcRZString@@@_STL@@V1@H@_STL@@YAXPAVcRZString@@0U?$less@VcRZString@@@0@0PAH@Z
// submitted: ploppable-llama; model claude-opus-5-5
