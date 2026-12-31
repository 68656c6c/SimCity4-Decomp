#include <map>

typedef std::pair<const unsigned int, bool> tEntry;
typedef std::_Rb_tree<unsigned int, tEntry, std::_Select1st<tEntry>, std::less<unsigned int>, std::allocator<tEntry> > tTree;
template tTree::~_Rb_tree();
// @place 0076B9F0 ??1?$_Rb_tree@IU?$pair@$$CBI_N@_STL@@U?$_Select1st@U?$pair@$$CBI_N@_STL@@@2@U?$less@I@2@V?$allocator@U?$pair@$$CBI_N@_STL@@@2@@_STL@@QAE@XZ
