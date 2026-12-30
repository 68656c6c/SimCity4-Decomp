#include <string.h>
#include <string>
#include <algorithm>
#include "cRZString.h"
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }
#include "gzcom.h"

// @place 00663D80 ??$__introsort_loop@PAVcRZString@@V1@HU?$less@VcRZString@@@_STL@@@_STL@@YAXPAVcRZString@@00HU?$less@VcRZString@@@0@@Z
template void std::__introsort_loop<cRZString*, cRZString, int, std::less<cRZString> >(cRZString*, cRZString*, cRZString*, int, std::less<cRZString>);
// submitted: ploppable-llama; model claude-opus-5-5
