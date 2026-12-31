#include <vector>
#include "cIGZWin.h"
#include "cRZAutoRefCount.h"

typedef std::vector<cRZAutoRefCount<cIGZWin> > tContainer;
template void tContainer::push_back(const cRZAutoRefCount<cIGZWin> &);
// @place 00442E40 ?push_back@?$vector@V?$cRZAutoRefCount@VcIGZWin@@@@V?$allocator@V?$cRZAutoRefCount@VcIGZWin@@@@@_STL@@@_STL@@QAEXABV?$cRZAutoRefCount@VcIGZWin@@@@@Z
