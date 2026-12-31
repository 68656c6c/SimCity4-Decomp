// d26 draft batch: nested int-set / map-of-set 0x419180-0x41BE50

#include <map>
#include <set>
struct K_004196C0 { long k; bool operator<(const K_004196C0 &o) const { return k < o.k; } };
template class std::map<K_004196C0, std::set<long> >;
// @place 004196C0 ?erase@?$_Rb_tree@UK_004196C0@@U?$pair@$$CBUK_004196C0@@V?$set@JU?$less@J@_STL@@V?$allocator@J@2@@_STL@@@_STL@@U?$_Select1st@U?$pair@$$CBUK_004196C0@@V?$set@JU?$less@J@_STL@@V?$allocator@J@2@@_STL@@@_STL@@@3@U?$less@UK_004196C0@@@3@V?$allocator@U?$pair@$$CBUK_004196C0@@V?$set@JU?$less@J@_STL@@V?$allocator@J@2@@_STL@@@_STL@@@3@@_STL@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBUK_004196C0@@V?$set@JU?$less@J@_STL@@V?$allocator@J@2@@_STL@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBUK_004196C0@@V?$set@JU?$less@J@_STL@@V?$allocator@J@2@@_STL@@@_STL@@@2@@2@@Z
// @place 00418B10 ?_M_erase@?$_Rb_tree@JJU?$_Identity@J@_STL@@U?$less@J@2@V?$allocator@J@2@@_STL@@AAEXPAU?$_Rb_tree_node@J@2@@Z
