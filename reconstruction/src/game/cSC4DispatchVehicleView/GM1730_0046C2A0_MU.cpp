#include <set>

typedef std::_Rb_tree<long, long, std::_Identity<long>, std::less<long>, std::allocator<long> > tTree;
template std::pair<tTree::iterator, tTree::iterator> tTree::equal_range(const long &);
// @place 0046C2A0 ?equal_range@?$_Rb_tree@JJU?$_Identity@J@_STL@@U?$less@J@2@V?$allocator@J@2@@_STL@@QAE?AU?$pair@U?$_Rb_tree_iterator@JU?$_Nonconst_traits@J@_STL@@@_STL@@U12@@2@ABJ@Z
