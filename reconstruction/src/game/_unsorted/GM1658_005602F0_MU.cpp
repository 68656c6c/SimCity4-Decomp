//@@block 005602F0
#include <deque>
// ---- generated vtable types (work/gx/vtypes.py): use these, do not redefine; adjust param/return types only ----
template <class T> struct W_prmw_005602F0 { T v; W_prmw_005602F0() {} W_prmw_005602F0(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_005602F0 &operator=(T x) { v = x; return *this; } };
// ---- end generated types ----
struct G196VB_005602F0_005602F0 { virtual void a0_005602F0(); virtual void a1_005602F0(); virtual void Release(); };
struct G196Mx_005602F0_005602F0 : virtual G196VB_005602F0_005602F0 { virtual void m0_005602F0(); };
struct G196U_005602F0_005602F0 { virtual void a0_005602F0(); virtual void a1_005602F0(); virtual void Release(); };
struct G196E_005602F0_005602F0 { G196U_005602F0_005602F0 *p; W_prmw_005602F0<int> x; };
struct G196S_005602F0_005602F0 {
    char pad_0xad[0x258]; G196Mx_005602F0_005602F0 *m1; G196Mx_005602F0_005602F0 *m2; char pad_0x260[0x27c-0x260];
    std::deque<G196E_005602F0_005602F0> q;
    bool FUN_00555310_005602F0();
    void FUN_0055be00_005602F0();
    bool Shutdown();
};
template <class R_005602F0, class T> inline void RelC_prm_005602F0(T *&p) { if (p) { T *t = p; p = 0; ((R_005602F0 *)t)->Release(); } }
#pragma code_seg(".text$005602F0")
bool G196S_005602F0_005602F0::Shutdown()
{
    G196Mx_005602F0_005602F0 *t;
    bool r = FUN_00555310_005602F0();
    if (m1)
    {
        G196Mx_005602F0_005602F0 *t1 = m1;
        m1 = 0;
        G196VB_005602F0_005602F0 *b = t1;
        b->Release();
    }
    if (m2)
    {
        t = m2;
        m2 = 0;
        t->Release();
    }
    std::deque<G196E_005602F0_005602F0>::iterator it;
    for (it = q.begin(); it != q.end(); ++it)
    {
        RelC_prm_005602F0<G196U_005602F0_005602F0>(it->p);
    }
    q.clear();
    FUN_0055be00_005602F0();
    return r;
}
#pragma code_seg()


