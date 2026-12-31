#include <map>

typedef std::pair<const short, float> tEntry;
typedef std::_Rb_tree<short, tEntry, std::_Select1st<tEntry>, std::less<short>, std::allocator<tEntry> > tTree;
template std::pair<tTree::iterator, tTree::iterator> tTree::equal_range(const short &);
// @place 0066B440 ?equal_range@?$_Rb_tree@FU?$pair@$$CBFM@_STL@@U?$_Select1st@U?$pair@$$CBFM@_STL@@@2@U?$less@F@2@V?$allocator@U?$pair@$$CBFM@_STL@@@2@@_STL@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBFM@_STL@@U?$_Nonconst_traits@U?$pair@$$CBFM@_STL@@@2@@_STL@@U12@@2@ABF@Z
