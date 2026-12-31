#include <map>
#include <vector>
#include "cRZString.h"

typedef std::pair<const cRZString, std::vector<unsigned int> > tEntry;
typedef std::_Rb_tree<cRZString, tEntry, std::_Select1st<tEntry>, std::less<cRZString>, std::allocator<tEntry> > tTree;
template void tTree::_M_erase(std::_Rb_tree_node<tEntry> *);
// @place 00804ED0 ?_M_erase@?$_Rb_tree@VcRZString@@U?$pair@$$CBVcRZString@@V?$vector@IV?$allocator@I@_STL@@@_STL@@@_STL@@U?$_Select1st@U?$pair@$$CBVcRZString@@V?$vector@IV?$allocator@I@_STL@@@_STL@@@_STL@@@3@U?$less@VcRZString@@@3@V?$allocator@U?$pair@$$CBVcRZString@@V?$vector@IV?$allocator@I@_STL@@@_STL@@@_STL@@@3@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVcRZString@@V?$vector@IV?$allocator@I@_STL@@@_STL@@@_STL@@@2@@Z
// 00804ED0: rb-tree _M_erase of a map whose value (at +0x10) has a vtable base and two owned buffers
