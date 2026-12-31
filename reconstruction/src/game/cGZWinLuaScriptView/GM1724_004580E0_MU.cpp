#include <list>
#include "cRZString.h"

typedef std::list<cRZString> tContainer;
template void tContainer::push_back(const cRZString &);
// @place 004580E0 ?push_back@?$list@VcRZString@@V?$allocator@VcRZString@@@_STL@@@_STL@@QAEXABVcRZString@@@Z
