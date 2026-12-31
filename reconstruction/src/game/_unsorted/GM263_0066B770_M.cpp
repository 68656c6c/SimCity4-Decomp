#include <map>

typedef std::pair<const short, float> tEntry;
typedef std::_Rb_tree<short, tEntry, std::_Select1st<tEntry>, std::less<short>, std::allocator<tEntry> > tTree;
template tTree::iterator tTree::insert_unique(tTree::iterator, const tEntry &);
// @place 0066B770 ?insert_unique@?$_Rb_tree@FU?$pair@$$CBFM@_STL@@U?$_Select1st@U?$pair@$$CBFM@_STL@@@2@U?$less@F@2@V?$allocator@U?$pair@$$CBFM@_STL@@@2@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBFM@_STL@@U?$_Nonconst_traits@U?$pair@$$CBFM@_STL@@@2@@2@U32@ABU?$pair@$$CBFM@2@@Z
