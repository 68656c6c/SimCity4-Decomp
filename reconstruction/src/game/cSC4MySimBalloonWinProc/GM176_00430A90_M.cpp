#include <vector>
#include "cIGZWin.h"
#include "cRZAutoRefCount.h"

typedef std::vector<cRZAutoRefCount<cIGZWin> > tContainer;
template void tContainer::_M_insert_overflow(cRZAutoRefCount<cIGZWin> *, const cRZAutoRefCount<cIGZWin> &, const std::__false_type &, unsigned int, bool);
// @place 00430A90 ?_M_insert_overflow@?$vector@V?$cRZAutoRefCount@VcIGZWin@@@@V?$allocator@V?$cRZAutoRefCount@VcIGZWin@@@@@_STL@@@_STL@@IAEXPAV?$cRZAutoRefCount@VcIGZWin@@@@ABV3@ABU__false_type@2@I_N@Z
