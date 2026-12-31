#include <set>

typedef std::_Rb_tree<unsigned long, unsigned long, std::_Identity<unsigned long>, std::less<unsigned long>, std::allocator<unsigned long> > tTree;
template tTree::iterator tTree::_M_insert(std::_Rb_tree_node_base *, std::_Rb_tree_node_base *, const unsigned long &, std::_Rb_tree_node_base *);
// @place 0047C090 ?_M_insert@?$_Rb_tree@KKU?$_Identity@K@_STL@@U?$less@K@2@V?$allocator@K@2@@_STL@@AAE?AU?$_Rb_tree_iterator@KU?$_Nonconst_traits@K@_STL@@@2@PAU_Rb_tree_node_base@2@0ABK0@Z
