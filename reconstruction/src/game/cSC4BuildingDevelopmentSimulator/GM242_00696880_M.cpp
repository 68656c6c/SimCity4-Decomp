#include <map>

typedef std::pair<const unsigned int, unsigned int> tEntry;
typedef std::_Rb_tree<unsigned int, tEntry, std::_Select1st<tEntry>, std::less<unsigned int>, std::allocator<tEntry> > tTree;
template tTree::iterator tTree::_M_insert(std::_Rb_tree_node_base *, std::_Rb_tree_node_base *, const tEntry &, std::_Rb_tree_node_base *);
// @place 00696880 ?_M_insert@?$_Rb_tree@IU?$pair@$$CBII@_STL@@U?$_Select1st@U?$pair@$$CBII@_STL@@@2@U?$less@I@2@V?$allocator@U?$pair@$$CBII@_STL@@@2@@_STL@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBII@_STL@@U?$_Nonconst_traits@U?$pair@$$CBII@_STL@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBII@2@0@Z
