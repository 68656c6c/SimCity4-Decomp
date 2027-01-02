#include <list>
struct Key_7A90_00667A90 { unsigned t, g, i; __forceinline Key_7A90_00667A90() : t(0), g(0), i(0) {} };
struct Res_7A90_00667A90 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual bool GetKey(Key_7A90_00667A90 *k); };
struct A_7A90_00667A90 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void a4(); virtual void a5();
    virtual Res_7A90_00667A90 *Get(); virtual void Set(Res_7A90_00667A90 *r, bool b); };
struct B_7A90_00667A90 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void a4(); virtual void a5(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual Res_7A90_00667A90 *Get(); virtual void Set(Res_7A90_00667A90 *r, bool b); };
struct T_7A90_00667A90 {
    char pad_u1[0x2c];
    std::list<B_7A90_00667A90 *> lb;
    char pad_0x30[0x3c - 0x30];
    std::list<A_7A90_00667A90 *> la;
    bool processCohortChange(unsigned g, unsigned i);
};
#pragma code_seg(".text$00667A90")
bool T_7A90_00667A90::processCohortChange(unsigned g, unsigned i)
{
    std::list<A_7A90_00667A90 *>::iterator ea = la.end();
    for (std::list<A_7A90_00667A90 *>::iterator it = la.begin(); it != ea; ++it)
    {
        A_7A90_00667A90 *a = *it;
        Res_7A90_00667A90 *r = a->Get();
        if (r)
        {
            Key_7A90_00667A90 k;
            if (r->GetKey(&k) && k.g == g && k.i == i)
                a->Set(r, true);
        }
    }
    std::list<B_7A90_00667A90 *>::iterator eb = lb.end();
    for (std::list<B_7A90_00667A90 *>::iterator jt = lb.begin(); jt != eb; ++jt)
    {
        B_7A90_00667A90 *b = *jt;
        Res_7A90_00667A90 *r = b->Get();
        if (r)
        {
            Key_7A90_00667A90 k;
            if (r->GetKey(&k) && k.g == g && k.i == i)
                b->Set(r, true);
        }
    }
    return true;
}
#pragma code_seg()

