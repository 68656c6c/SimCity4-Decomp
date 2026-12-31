#include <map>
#include "cRZString.h"

typedef std::pair<const long, cRZString> tEntry;
typedef std::_Rb_tree<long, tEntry, std::_Select1st<tEntry>, std::less<long>, std::allocator<tEntry> > tTree;
template std::_Rb_tree_node<tEntry> * tTree::_M_find(const long &) const;
// @place 004B5C40 ?_M_find@?$_Rb_tree@JU?$pair@$$CBJVcRZString@@@_STL@@U?$_Select1st@U?$pair@$$CBJVcRZString@@@_STL@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVcRZString@@@_STL@@@2@@_STL@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBJVcRZString@@@_STL@@@2@ABJ@Z
