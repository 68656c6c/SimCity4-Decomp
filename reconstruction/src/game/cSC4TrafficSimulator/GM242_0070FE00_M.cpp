#include <set>

typedef std::_Rb_tree<unsigned short, unsigned short, std::_Identity<unsigned short>, std::less<unsigned short>, std::allocator<unsigned short> > tTree;
template tTree::iterator tTree::_M_insert(std::_Rb_tree_node_base *, std::_Rb_tree_node_base *, const unsigned short &, std::_Rb_tree_node_base *);
// @place 0070FE00 ?_M_insert@?$_Rb_tree@GGU?$_Identity@G@_STL@@U?$less@G@2@V?$allocator@G@2@@_STL@@AAE?AU?$_Rb_tree_iterator@GU?$_Nonconst_traits@G@_STL@@@2@PAU_Rb_tree_node_base@2@0ABG0@Z
