struct Rc_5783D0_005783D0 { virtual void vfn_0x00(); virtual void AddRef(); };
struct E_5783D0_005783D0 {
    int a, b, c, d;
    Rc_5783D0_005783D0 *p;
    __forceinline E_5783D0_005783D0(int a_, int b_, int c_, Rc_5783D0_005783D0 *p_, int d_) : a(a_), b(b_), c(c_), d(d_), p(p_) { if (p) p->AddRef(); }
};
#include <vector>
struct G_5783D0_005783D0 { char p[0xf08]; char flag; };
extern G_5783D0_005783D0 *g_b43cd8_005783D0;
struct T_5783D0_005783D0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void Notify();
    char pad_u1[0xbc];
    int last;
    std::vector<E_5783D0_005783D0> v;
    bool RegisterDisasterLocation(int a, int b, int c, Rc_5783D0_005783D0 *p, int d, bool f);
};
#pragma code_seg(".text$005783D0")
bool T_5783D0_005783D0::RegisterDisasterLocation(int a, int b, int c, Rc_5783D0_005783D0 *p, int d, bool f)
{
    v.push_back(E_5783D0_005783D0(a, b, c, p, d));
    last = v.size() - 1;
    if (f && g_b43cd8_005783D0->flag)
        Notify();
    return true;
}
#pragma code_seg()







