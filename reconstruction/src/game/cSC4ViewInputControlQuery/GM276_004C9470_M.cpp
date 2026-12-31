#include <map>

typedef std::pair<const unsigned long, unsigned short> tEntry;
typedef std::_Rb_tree<unsigned long, tEntry, std::_Select1st<tEntry>, std::less<unsigned long>, std::allocator<tEntry> > tTree;
template tTree::_Rb_tree(const tTree &);
// @place 004C9470 ??0?$_Rb_tree@KU?$pair@$$CBKG@_STL@@U?$_Select1st@U?$pair@$$CBKG@_STL@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKG@_STL@@@2@@_STL@@QAE@ABV01@@Z
