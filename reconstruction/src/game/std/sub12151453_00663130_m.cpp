// cRZString with the std::string base first: cl then runs the string copy ctor before the three vptr stores, as the original does (MSVC still puts the polymorphic base at offset 0).

#include <string.h>
#include <string>

#include <algorithm>
#include <functional>
#include "cRZString.h"
template void std::make_heap<cRZString *, std::less<cRZString> >(cRZString *, cRZString *, std::less<cRZString>);
// @place 00663130 ??$__adjust_heap@PAVcRZString@@HV1@U?$less@VcRZString@@@_STL@@@_STL@@YAXPAVcRZString@@HHV1@U?$less@VcRZString@@@0@@Z
// submitted: ploppable-llama; model claude-opus-5-5
