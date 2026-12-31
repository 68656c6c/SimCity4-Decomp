#include <list>
#include "cRZString.h"

typedef std::_List_base<cRZString, std::allocator<cRZString> > tContainer;
template tContainer::_List_base(const std::allocator<cRZString> &);
// @place 0043AEF0 ??0?$_List_base@VcRZString@@V?$allocator@VcRZString@@@_STL@@@_STL@@QAE@ABV?$allocator@VcRZString@@@1@@Z
