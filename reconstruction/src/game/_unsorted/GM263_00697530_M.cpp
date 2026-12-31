#include <map>

typedef std::pair<const long, long> tEntry;
typedef std::_Rb_tree<long, tEntry, std::_Select1st<tEntry>, std::less<long>, std::allocator<tEntry> > tTree;
template tTree::iterator tTree::insert_unique(tTree::iterator, const tEntry &);
// @place 00697530 ?insert_unique@?$_Rb_tree@JU?$pair@$$CBJJ@_STL@@U?$_Select1st@U?$pair@$$CBJJ@_STL@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJJ@_STL@@@2@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJJ@_STL@@U?$_Nonconst_traits@U?$pair@$$CBJJ@_STL@@@2@@2@U32@ABU?$pair@$$CBJJ@2@@Z
