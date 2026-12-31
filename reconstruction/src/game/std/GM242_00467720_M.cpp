#include <set>
#include "cISC4Lot.h"
#include "cRZAutoRefCount.h"

typedef std::_Rb_tree<cRZAutoRefCount<cISC4Lot>, cRZAutoRefCount<cISC4Lot>, std::_Identity<cRZAutoRefCount<cISC4Lot> >, std::less<cRZAutoRefCount<cISC4Lot> >, std::allocator<cRZAutoRefCount<cISC4Lot> > > tTree;
template tTree::iterator tTree::_M_insert(std::_Rb_tree_node_base *, std::_Rb_tree_node_base *, const cRZAutoRefCount<cISC4Lot> &, std::_Rb_tree_node_base *);
// @place 00467720 ?_M_insert@?$_Rb_tree@V?$cRZAutoRefCount@VcISC4Lot@@@@V1@U?$_Identity@V?$cRZAutoRefCount@VcISC4Lot@@@@@_STL@@U?$less@V?$cRZAutoRefCount@VcISC4Lot@@@@@3@V?$allocator@V?$cRZAutoRefCount@VcISC4Lot@@@@@3@@_STL@@AAE?AU?$_Rb_tree_iterator@V?$cRZAutoRefCount@VcISC4Lot@@@@U?$_Nonconst_traits@V?$cRZAutoRefCount@VcISC4Lot@@@@@_STL@@@2@PAU_Rb_tree_node_base@2@0ABV?$cRZAutoRefCount@VcISC4Lot@@@@0@Z
