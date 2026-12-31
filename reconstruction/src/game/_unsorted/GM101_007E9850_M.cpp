#include <list>
#include "cISC4Advice.h"
#include "cRZAutoRefCount.h"

typedef std::list<cRZAutoRefCount<cISC4Advice> > tContainer;
template void tContainer::pop_front();
// @place 007E9850 ?pop_front@?$list@V?$cRZAutoRefCount@VcISC4Advice@@@@V?$allocator@V?$cRZAutoRefCount@VcISC4Advice@@@@@_STL@@@_STL@@QAEXXZ
