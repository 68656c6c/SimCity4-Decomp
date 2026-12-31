#include <map>
#include <string>

typedef std::pair<const int, std::string> tEntry;
typedef std::_Rb_tree<int, tEntry, std::_Select1st<tEntry>, std::less<int>, std::allocator<tEntry> > tTree;
template void tTree::clear();
// @place 0066F8A0 ?clear@?$_Rb_tree@HU?$pair@$$CBHV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@@_STL@@U?$_Select1st@U?$pair@$$CBHV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@@_STL@@@2@@_STL@@QAEXXZ
