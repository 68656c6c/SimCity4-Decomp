#include <list>
#include <vector>

typedef std::vector<std::list<long> > tContainer;
template void tContainer::_M_insert_overflow(std::list<long> *, const std::list<long> &, const std::__false_type &, unsigned int, bool);
// @place 0051A160 ?_M_insert_overflow@?$vector@V?$list@JV?$allocator@J@_STL@@@_STL@@V?$allocator@V?$list@JV?$allocator@J@_STL@@@_STL@@@2@@_STL@@IAEXPAV?$list@JV?$allocator@J@_STL@@@2@ABV32@ABU__false_type@2@I_N@Z
