struct U {
    virtual void a0(); virtual void a1(); virtual void Release(); virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3(); virtual unsigned Type(); virtual void c0(); virtual bool Q9(unsigned f);
};
struct O {
    virtual bool QI(unsigned id, U **out);
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void b0(); virtual void b1();
    virtual unsigned Type();
        virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
        virtual void d0(); virtual void d1();
        virtual bool Vf(int x);
};
struct G {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3();
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual void d0(); virtual void d1(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual int Get();
};
struct F4b8880 { bool Fn(O *o); };
#pragma code_seg(".text$004B8880")
bool F4b8880::Fn(O *o)
{
    switch (o->Type()) {
    case 0x74758926:
    case 0x278128a0:
    case 0x2890d4de:
    case 0xc772bf98: {
        bool bl = true;
        if ((*(G **)0xb43dc4)->Get() == 3) {
            U *p = 0;
            if (o->QI(0xa821ef94, &p)) {
                if (p->Q9(0x1f4f)) bl = false;
            }
            if (p) p->Release();
        }
        if (!o->Vf(2)) bl = false;
        return bl;
    }
    case 0xa823821e: {
        U *p = 0;
        if (o->QI(0xe9793a65, &p)) {
            if (p->Type() == 0xab72fbb3) {
                if (p) p->Release();
                return true;
            }
        }
        if (p) p->Release();
        break;
    }
    }
    return false;
}
#pragma code_seg()





