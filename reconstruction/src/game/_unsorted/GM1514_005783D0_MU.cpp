//@@block 005783D0
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Rc_5783D0_005783D0 { V1 virtual void AddRef(); };
struct E_5783D0_005783D0 {
    int a, b, c, d;
    Rc_5783D0_005783D0 *p;
    __forceinline E_5783D0_005783D0(int a_, int b_, int c_, Rc_5783D0_005783D0 *p_, int d_) : a(a_), b(b_), c(c_), d(d_), p(p_) { if (p) p->AddRef(); }
};
#include <vector>
struct G_5783D0_005783D0 { char p[0xf08]; char flag; };
extern G_5783D0_005783D0 *g_b43cd8_005783D0;
struct T_5783D0_005783D0 {
    V4 V4 V1 V1 V1 virtual void Notify();
    char pad_u1[0xbc];
    int last;
    std::vector<E_5783D0_005783D0> v;
    bool Add(int a, int b, int c, Rc_5783D0_005783D0 *p, int d, bool f);
};
#pragma code_seg(".text$005783D0")
bool T_5783D0_005783D0::Add(int a, int b, int c, Rc_5783D0_005783D0 *p, int d, bool f)
{
    v.push_back(E_5783D0_005783D0(a, b, c, p, d));
    last = v.size() - 1;
    if (f && g_b43cd8_005783D0->flag)
        Notify();
    return true;
}
#pragma code_seg()







