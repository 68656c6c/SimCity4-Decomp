#include <map>

typedef std::pair<const long, long> tEntry;
typedef std::_Rb_tree<long, tEntry, std::_Select1st<tEntry>, std::less<long>, std::allocator<tEntry> > tTree;
template tTree::iterator tTree::_M_insert(std::_Rb_tree_node_base *, std::_Rb_tree_node_base *, const tEntry &, std::_Rb_tree_node_base *);
// @place 007478F0 ?_M_insert@?$_Rb_tree@JU?$pair@$$CBJJ@_STL@@U?$_Select1st@U?$pair@$$CBJJ@_STL@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJJ@_STL@@@2@@_STL@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJJ@_STL@@U?$_Nonconst_traits@U?$pair@$$CBJJ@_STL@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBJJ@2@0@Z
