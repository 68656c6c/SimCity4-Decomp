#include <list>
#include "cRZString.h"

typedef std::list<cRZString> tContainer;
template void tContainer::remove(const cRZString &);
// @place 007B6EF0 ?remove@?$list@VcRZString@@V?$allocator@VcRZString@@@_STL@@@_STL@@QAEXABVcRZString@@@Z
// submitted: d1-c; model claude-opus-5-5
