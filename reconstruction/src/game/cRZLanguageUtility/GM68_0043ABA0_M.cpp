#include <list>
#include "cRZString.h"

typedef std::_List_base<cRZString, std::allocator<cRZString> > tContainer;
template void tContainer::clear();
// @place 0043ABA0 ?clear@?$_List_base@VcRZString@@V?$allocator@VcRZString@@@_STL@@@_STL@@QAEXXZ
