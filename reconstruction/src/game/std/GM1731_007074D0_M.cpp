#include <map>
struct K7074D0 { int a, b; };
struct L7074D0 { bool operator()(const K7074D0 &x, const K7074D0 &y) const { return x.a < y.a || (!(y.a < x.a) && x.b < y.b); } };
typedef std::map<K7074D0, int, L7074D0> M7074D0;
// @place 007074D0 ??A?$map@UK7074D0@@HUL7074D0@@V?$allocator@U?$pair@$$CBUK7074D0@@H@_STL@@@_STL@@@_STL@@QAEAAHABUK7074D0@@@Z
template int &M7074D0::operator[](const K7074D0 &);
// @place 0063C070 ?_M_lower_bound@?$_Rb_tree@UK7074D0@@U?$pair@$$CBUK7074D0@@H@_STL@@U?$_Select1st@U?$pair@$$CBUK7074D0@@H@_STL@@@3@UL7074D0@@V?$allocator@U?$pair@$$CBUK7074D0@@H@_STL@@@3@@_STL@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBUK7074D0@@H@_STL@@@2@ABUK7074D0@@@Z
// @place 00705B80 ?_M_insert@?$_Rb_tree@UK7074D0@@U?$pair@$$CBUK7074D0@@H@_STL@@U?$_Select1st@U?$pair@$$CBUK7074D0@@H@_STL@@@3@UL7074D0@@V?$allocator@U?$pair@$$CBUK7074D0@@H@_STL@@@3@@_STL@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBUK7074D0@@H@_STL@@U?$_Nonconst_traits@U?$pair@$$CBUK7074D0@@H@_STL@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBUK7074D0@@H@2@0@Z
