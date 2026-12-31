#include <map>
#include <set>

typedef std::pair<const unsigned int, std::set<__int64> > tEntry;
typedef std::_Rb_tree<unsigned int, tEntry, std::_Select1st<tEntry>, std::less<unsigned int>, std::allocator<tEntry> > tTree;
template tTree::iterator tTree::_M_insert(std::_Rb_tree_node_base *, std::_Rb_tree_node_base *, const tEntry &, std::_Rb_tree_node_base *);
// @place 0069A610 ?_M_insert@?$_Rb_tree@IU?$pair@$$CBIV?$set@_JU?$less@_J@_STL@@V?$allocator@_J@2@@_STL@@@_STL@@U?$_Select1st@U?$pair@$$CBIV?$set@_JU?$less@_J@_STL@@V?$allocator@_J@2@@_STL@@@_STL@@@2@U?$less@I@2@V?$allocator@U?$pair@$$CBIV?$set@_JU?$less@_J@_STL@@V?$allocator@_J@2@@_STL@@@_STL@@@2@@_STL@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBIV?$set@_JU?$less@_J@_STL@@V?$allocator@_J@2@@_STL@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBIV?$set@_JU?$less@_J@_STL@@V?$allocator@_J@2@@_STL@@@_STL@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBIV?$set@_JU?$less@_J@_STL@@V?$allocator@_J@2@@_STL@@@2@0@Z
