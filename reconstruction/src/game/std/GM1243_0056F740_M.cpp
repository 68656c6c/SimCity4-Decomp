

#include <vector>
void RZSTLFree(void *p);
struct I_0056F740 { virtual void a0(); virtual void AddRef(); virtual void Release(); };
struct RP_0056F740 {
    I_0056F740 *p;
    RP_0056F740();
    RP_0056F740(const RP_0056F740 &o) : p(o.p) { if (p) p->AddRef(); }
    ~RP_0056F740() { if (p) p->Release(); }
};
struct B_0056F740 {
    void *p; int a, b;
    B_0056F740();
    ~B_0056F740() { if (p) RZSTLFree(p); }
};
struct F_0056F740 {
    RP_0056F740 a4, a8;
    int pad[5];
    B_0056F740 b20, b2c;
    F_0056F740();
    F_0056F740(const F_0056F740 &o);
};
struct T_0056F740 { RP_0056F740 r; F_0056F740 f; char c; };
template class std::vector<T_0056F740>;

// @place 0056F740 ??$__destroy_aux@PAUT_0056F740@@@_STL@@YAXPAUT_0056F740@@0ABU__false_type@0@@Z




