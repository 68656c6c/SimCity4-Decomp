#include <list>
#include "cRZString.h"

template bool std::operator==<cRZString, std::allocator<cRZString> >(const std::list<cRZString> &, const std::list<cRZString> &);
// @place 007B6C60 ??$?8VcRZString@@V?$allocator@VcRZString@@@_STL@@@_STL@@YA_NABV?$list@VcRZString@@V?$allocator@VcRZString@@@_STL@@@0@0@Z
