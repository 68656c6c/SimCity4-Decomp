#include <map>
#include "cISC4Advisor.h"
#include "cRZAutoRefCount.h"

typedef std::map<long, cRZAutoRefCount<cISC4Advisor> > tContainer;
template void tContainer::erase(std::_Rb_tree_iterator<std::pair<const long, cRZAutoRefCount<cISC4Advisor> >, std::_Nonconst_traits<std::pair<const long, cRZAutoRefCount<cISC4Advisor> > > >);
// @place 00418DB0 ?erase@?$map@JV?$cRZAutoRefCount@VcISC4Advisor@@@@U?$less@J@_STL@@V?$allocator@U?$pair@$$CBJV?$cRZAutoRefCount@VcISC4Advisor@@@@@_STL@@@3@@_STL@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBJV?$cRZAutoRefCount@VcISC4Advisor@@@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBJV?$cRZAutoRefCount@VcISC4Advisor@@@@@_STL@@@2@@2@@Z
