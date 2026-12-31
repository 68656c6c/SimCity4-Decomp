#include <set>

typedef std::_Rb_tree<unsigned long, unsigned long, std::_Identity<unsigned long>, std::less<unsigned long>, std::allocator<unsigned long> > tTree;
template std::_Rb_tree_node<unsigned long> * tTree::_M_find(const unsigned long &) const;
// @place 00426AA0 ?_M_find@?$_Rb_tree@KKU?$_Identity@K@_STL@@U?$less@K@2@V?$allocator@K@2@@_STL@@ABEPAU?$_Rb_tree_node@K@2@ABK@Z
