#include <map>
#include <set>
#include "cRZString.h"

typedef std::set<cRZString> tContainer;
template std::pair<std::_Rb_tree_iterator<cRZString, std::_Const_traits<cRZString> >, bool> tContainer::insert(const cRZString &);
// @place 004DFC60 ?insert@?$set@VcRZString@@U?$less@VcRZString@@@_STL@@V?$allocator@VcRZString@@@3@@_STL@@QAE?AU?$pair@U?$_Rb_tree_iterator@VcRZString@@U?$_Const_traits@VcRZString@@@_STL@@@_STL@@_N@2@ABVcRZString@@@Z
