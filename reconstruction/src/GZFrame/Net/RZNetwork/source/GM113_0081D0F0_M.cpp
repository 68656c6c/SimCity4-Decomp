#include <map>
#include "cRZString.h"

typedef std::pair<const cRZString, cRZString> tEntry;
typedef std::_Rb_tree<cRZString, tEntry, std::_Select1st<tEntry>, std::less<cRZString>, std::allocator<tEntry> > tTree;
template void tTree::_M_erase(std::_Rb_tree_node<tEntry> *);
// @place 0081D0F0 ?_M_erase@?$_Rb_tree@VcRZString@@U?$pair@$$CBVcRZString@@V1@@_STL@@U?$_Select1st@U?$pair@$$CBVcRZString@@V1@@_STL@@@3@U?$less@VcRZString@@@3@V?$allocator@U?$pair@$$CBVcRZString@@V1@@_STL@@@3@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVcRZString@@V1@@_STL@@@2@@Z
