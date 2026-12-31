#include <set>

typedef std::_Rb_tree<void *, void *, std::_Identity<void *>, std::less<void *>, std::allocator<void *> > tTree;
template std::_Rb_tree_node<void *> * tTree::_M_copy(std::_Rb_tree_node<void *> *, std::_Rb_tree_node<void *> *);
// @place 00418E00 ?_M_copy@?$_Rb_tree@PAXPAXU?$_Identity@PAX@_STL@@U?$less@PAX@2@V?$allocator@PAX@2@@_STL@@AAEPAU?$_Rb_tree_node@PAX@2@PAU32@0@Z
