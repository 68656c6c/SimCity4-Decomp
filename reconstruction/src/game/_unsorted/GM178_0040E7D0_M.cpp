#include <map>

typedef std::pair<const unsigned long, std::pair<long, long> > tEntry;
typedef std::_Rb_tree<unsigned long, tEntry, std::_Select1st<tEntry>, std::less<unsigned long>, std::allocator<tEntry> > tTree;
template tTree::iterator tTree::_M_insert(std::_Rb_tree_node_base *, std::_Rb_tree_node_base *, const tEntry &, std::_Rb_tree_node_base *);
// @place 0040E7D0 ?_M_insert@?$_Rb_tree@KU?$pair@$$CBKU?$pair@JJ@_STL@@@_STL@@U?$_Select1st@U?$pair@$$CBKU?$pair@JJ@_STL@@@_STL@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKU?$pair@JJ@_STL@@@_STL@@@2@@_STL@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKU?$pair@JJ@_STL@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBKU?$pair@JJ@_STL@@@_STL@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBKU?$pair@JJ@_STL@@@2@0@Z
