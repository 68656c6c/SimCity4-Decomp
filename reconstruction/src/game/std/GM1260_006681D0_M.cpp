

#include <set>
struct I_006681D0 { virtual void Q(); virtual void Add(); virtual void Rel(); }; struct H_006681D0 { I_006681D0* p; H_006681D0():p(0){} ~H_006681D0(){ if (p) p->Rel(); } }; struct E_006681D0 { int k; H_006681D0 a; H_006681D0 b; bool operator<(const E_006681D0&o) const { return k<o.k; } };
template class std::set<E_006681D0>;
// @place 006681D0 ?erase@?$_Rb_tree@UE_006681D0@@U1@U?$_Identity@UE_006681D0@@@_STL@@U?$less@UE_006681D0@@@3@V?$allocator@UE_006681D0@@@3@@_STL@@QAEXU?$_Rb_tree_iterator@UE_006681D0@@U?$_Nonconst_traits@UE_006681D0@@@_STL@@@2@@Z







