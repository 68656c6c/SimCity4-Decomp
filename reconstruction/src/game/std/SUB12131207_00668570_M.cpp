#include <map>
struct K_8570 { unsigned int type, group, instance; };
inline bool operator<(const K_8570 &a, const K_8570 &b)
{
    if (a.type != b.type) return a.type < b.type;
    if (a.group != b.group) return a.group < b.group;
    return a.instance < b.instance;
}
// @place 00668570 ?erase@?$_Rb_tree@UK_8570@@U?$pair@$$CBUK_8570@@H@_STL@@U?$_Select1st@U?$pair@$$CBUK_8570@@H@_STL@@@3@U?$less@UK_8570@@@3@V?$allocator@U?$pair@$$CBUK_8570@@H@_STL@@@3@@_STL@@QAEIABUK_8570@@@Z
template std::map<K_8570, int>::size_type std::map<K_8570, int>::erase(const K_8570 &);
// @place 00667C00 ?_M_upper_bound@?$_Rb_tree@UK_8570@@U?$pair@$$CBUK_8570@@H@_STL@@U?$_Select1st@U?$pair@$$CBUK_8570@@H@_STL@@@3@U?$less@UK_8570@@@3@V?$allocator@U?$pair@$$CBUK_8570@@H@_STL@@@3@@_STL@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBUK_8570@@H@_STL@@@2@ABUK_8570@@@Z
// @place 00667BB0 ?_M_lower_bound@?$_Rb_tree@UK_8570@@U?$pair@$$CBUK_8570@@H@_STL@@U?$_Select1st@U?$pair@$$CBUK_8570@@H@_STL@@@3@U?$less@UK_8570@@@3@V?$allocator@U?$pair@$$CBUK_8570@@H@_STL@@@3@@_STL@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBUK_8570@@H@_STL@@@2@ABUK_8570@@@Z
