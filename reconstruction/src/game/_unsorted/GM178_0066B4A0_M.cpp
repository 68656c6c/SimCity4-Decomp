#include <map>

typedef std::pair<const short, float> tEntry;
typedef std::_Rb_tree<short, tEntry, std::_Select1st<tEntry>, std::less<short>, std::allocator<tEntry> > tTree;
template tTree::iterator tTree::_M_insert(std::_Rb_tree_node_base *, std::_Rb_tree_node_base *, const tEntry &, std::_Rb_tree_node_base *);
// @place 0066B4A0 ?_M_insert@?$_Rb_tree@FU?$pair@$$CBFM@_STL@@U?$_Select1st@U?$pair@$$CBFM@_STL@@@2@U?$less@F@2@V?$allocator@U?$pair@$$CBFM@_STL@@@2@@_STL@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBFM@_STL@@U?$_Nonconst_traits@U?$pair@$$CBFM@_STL@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBFM@2@0@Z
