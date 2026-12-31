#include <map>

typedef std::pair<const unsigned int, unsigned int> tEntry;
typedef std::_Rb_tree<unsigned int, tEntry, std::_Select1st<tEntry>, std::less<unsigned int>, std::allocator<tEntry> > tTree;
template tTree::_Rb_tree(const tTree &);
// @place 00712280 ??0?$_Rb_tree@IU?$pair@$$CBII@_STL@@U?$_Select1st@U?$pair@$$CBII@_STL@@@2@U?$less@I@2@V?$allocator@U?$pair@$$CBII@_STL@@@2@@_STL@@QAE@ABV01@@Z
