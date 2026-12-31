// cRZString with the std::string base first: cl then runs the string copy ctor before the three vptr stores, as the original does (MSVC still puts the polymorphic base at offset 0).

#include <string.h>
#include <string>
#include "cRZString.h"
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }

#include <algorithm>
#include <functional>
// out of line in the game (0x00662C60)
namespace _STL { template <> void __unguarded_linear_insert<cRZString *, cRZString, less<cRZString> >(cRZString *, cRZString, less<cRZString>); }
template void std::__unguarded_insertion_sort_aux<cRZString *, cRZString, std::less<cRZString> >(cRZString *, cRZString *, cRZString *, std::less<cRZString>);
// @place 00663030 ??$__unguarded_insertion_sort_aux@PAVcRZString@@V1@U?$less@VcRZString@@@_STL@@@_STL@@YAXPAVcRZString@@00U?$less@VcRZString@@@0@@Z
// submitted: ploppable-llama; model claude-opus-5-5
