#include <set>

typedef std::_Rb_tree<long, long, std::_Identity<long>, std::less<long>, std::allocator<long> > tTree;
template tTree::iterator tTree::_M_insert(std::_Rb_tree_node_base *, std::_Rb_tree_node_base *, const long &, std::_Rb_tree_node_base *);
// @place 0046BD80 ?_M_insert@?$_Rb_tree@JJU?$_Identity@J@_STL@@U?$less@J@2@V?$allocator@J@2@@_STL@@AAE?AU?$_Rb_tree_iterator@JU?$_Nonconst_traits@J@_STL@@@2@PAU_Rb_tree_node_base@2@0ABJ0@Z
