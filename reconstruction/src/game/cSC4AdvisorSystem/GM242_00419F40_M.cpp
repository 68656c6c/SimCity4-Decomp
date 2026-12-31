#include <map>
#include <set>

typedef std::pair<const long, std::set<void *> > tEntry;
typedef std::_Rb_tree<long, tEntry, std::_Select1st<tEntry>, std::less<long>, std::allocator<tEntry> > tTree;
template tTree::iterator tTree::_M_insert(std::_Rb_tree_node_base *, std::_Rb_tree_node_base *, const tEntry &, std::_Rb_tree_node_base *);
// @place 00419F40 ?_M_insert@?$_Rb_tree@JU?$pair@$$CBJV?$set@PAXU?$less@PAX@_STL@@V?$allocator@PAX@2@@_STL@@@_STL@@U?$_Select1st@U?$pair@$$CBJV?$set@PAXU?$less@PAX@_STL@@V?$allocator@PAX@2@@_STL@@@_STL@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$set@PAXU?$less@PAX@_STL@@V?$allocator@PAX@2@@_STL@@@_STL@@@2@@_STL@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJV?$set@PAXU?$less@PAX@_STL@@V?$allocator@PAX@2@@_STL@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBJV?$set@PAXU?$less@PAX@_STL@@V?$allocator@PAX@2@@_STL@@@_STL@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBJV?$set@PAXU?$less@PAX@_STL@@V?$allocator@PAX@2@@_STL@@@2@0@Z
