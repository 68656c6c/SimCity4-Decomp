#include <map>

typedef std::pair<const unsigned long, std::pair<long, long> > tEntry;
typedef std::_Rb_tree<unsigned long, tEntry, std::_Select1st<tEntry>, std::less<unsigned long>, std::allocator<tEntry> > tTree;
template tTree::iterator tTree::insert_unique(tTree::iterator, const tEntry &);
// @place 00603A70 ?insert_unique@?$_Rb_tree@KU?$pair@$$CBKU?$pair@JJ@_STL@@@_STL@@U?$_Select1st@U?$pair@$$CBKU?$pair@JJ@_STL@@@_STL@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKU?$pair@JJ@_STL@@@_STL@@@2@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKU?$pair@JJ@_STL@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBKU?$pair@JJ@_STL@@@_STL@@@2@@2@U32@ABU?$pair@$$CBKU?$pair@JJ@_STL@@@2@@Z
