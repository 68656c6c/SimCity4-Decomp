#include <set>

typedef std::_Rb_tree<void *, void *, std::_Identity<void *>, std::less<void *>, std::allocator<void *> > tTree;
template tTree::_Rb_tree(const tTree &);
// @place 00419180 ??0?$_Rb_tree@PAXPAXU?$_Identity@PAX@_STL@@U?$less@PAX@2@V?$allocator@PAX@2@@_STL@@QAE@ABV01@@Z
