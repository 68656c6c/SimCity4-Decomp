#include <map>
#include "cGZPersistResourceKey.h"

typedef std::pair<const long, std::pair<cGZPersistResourceKey, long> > tEntry;
typedef std::_Rb_tree<long, tEntry, std::_Select1st<tEntry>, std::less<long>, std::allocator<tEntry> > tTree;
template tTree::iterator tTree::_M_insert(std::_Rb_tree_node_base *, std::_Rb_tree_node_base *, const tEntry &, std::_Rb_tree_node_base *);
// @place 004322F0 ?_M_insert@?$_Rb_tree@JU?$pair@$$CBJU?$pair@UcGZPersistResourceKey@@J@_STL@@@_STL@@U?$_Select1st@U?$pair@$$CBJU?$pair@UcGZPersistResourceKey@@J@_STL@@@_STL@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJU?$pair@UcGZPersistResourceKey@@J@_STL@@@_STL@@@2@@_STL@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJU?$pair@UcGZPersistResourceKey@@J@_STL@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBJU?$pair@UcGZPersistResourceKey@@J@_STL@@@_STL@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBJU?$pair@UcGZPersistResourceKey@@J@_STL@@@2@0@Z
