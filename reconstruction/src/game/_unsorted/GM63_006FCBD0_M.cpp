#include <list>
#include <vector>

typedef std::_List_base<std::vector<unsigned char>, std::allocator<std::vector<unsigned char> > > tContainer;
template void tContainer::clear();
// @place 006FCBD0 ?clear@?$_List_base@V?$vector@EV?$allocator@E@_STL@@@_STL@@V?$allocator@V?$vector@EV?$allocator@E@_STL@@@_STL@@@2@@_STL@@QAEXXZ
