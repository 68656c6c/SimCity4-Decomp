struct Pair { float a, b; };
struct VP { Pair *b; Pair *e; Pair *c; void FUN_007c61a0(Pair *, Pair *, char *, int, int); };
struct Obj { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void rel(); };
struct Svc { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void b(); virtual char q(const unsigned *, unsigned, Obj **, int, int); };
struct M {
    int a; int b; int c; int d;
    void FUN_007d0410(); void FUN_005f4480(VP *); char FUN_005f4700(unsigned *, unsigned); float FUN_005f4250(float);
};
extern Svc *DAT_00b43ca8;
void RZSTLFree(void *block);
#pragma code_seg(".text$006FC9E0")
struct cSC4ResidentialSimulator_006FC9E0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual void b();
    virtual float f(); char GetGlobalLE(); };
char cSC4ResidentialSimulator_006FC9E0::GetGlobalLE() {
    Obj *o;
    unsigned g[3];
    g[0] = 0x6534284a; g[1] = 0xe7e2c2db; g[2] = 0x69189c84;
    if (DAT_00b43ca8->q(g, 0xa52160f5, &o, 0, 0)) {
        M m;
        m.FUN_007d0410();
        VP vp;
        vp.b = 0; vp.e = 0; vp.c = 0;
        Pair p;
        p.a = 0; p.b = 0;
        char junk;
        vp.FUN_007c61a0(0, &p, &junk, 1, 1);
        p.a = 200.0f; p.b = 200.0f;
        Pair *e = vp.e;
        if (e != vp.c) {
            if (e) {
                e->a = 200.0f;
                e->b = 200.0f;
                e = vp.e;
            }
            vp.e = e + 1;
        } else {
            vp.FUN_007c61a0(e, &p, &junk, 1, 1);
        }
        m.FUN_005f4480(&vp);
        m.FUN_005f4700(g, 0x6941a67f);
        o->rel();
        char res = (char)m.FUN_005f4250(f());
        if (vp.b) RZSTLFree(vp.b);
        if (m.a) RZSTLFree((void *)m.a);
        return res;
    }
    return 0;
}
#pragma code_seg()


