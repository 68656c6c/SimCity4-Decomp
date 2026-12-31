struct Ps { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char fc(unsigned); };
struct Rs { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void f8(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual Ps *f1c(); };
struct Reg { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char fc(unsigned *, unsigned, Rs **, int, int); };
struct Curve { int *d; int a[3]; Curve *FUN_007d0410(); char FUN_005f4700(unsigned *, unsigned); };
extern Reg *DAT_00b43ca8;
char __cdecl FUN_005fd4f0(void *, unsigned, void *);
char __cdecl FUN_005ff510(void *, unsigned, void *);
void RZSTLFree(void *block);
struct cSC4FlammabilitySimulator_006AEB50 {
    char unknown_0x00[0x80];
    int m80, m84, m88, m8c, m90, m94, m98, m9c, ma0, ma4;
    Curve *ma8;
    void ReadSimulatorTunableValues();
};
#pragma code_seg(".text$006AEB50")
void cSC4FlammabilitySimulator_006AEB50::ReadSimulatorTunableValues()
{
    Rs *r;
    unsigned key[3];
    m8c = 1;
    m90 = 0x28;
    m80 = 0x3f99999a;
    m84 = 0x3f8ccccd;
    int *pa = &m80;
    int *pb = &m84;
    m88 = 0x3f8ccccd;
    ma4 = 0x3c23d70a;
    m98 = 8;
    m9c = 0xc4;
    ma0 = 0x10;
    key[0] = 0x6534284a;
    key[1] = 0xe7e2c2db;
    key[2] = 0xa8f41ee3;
    if (DAT_00b43ca8->fc(key, 0xa52160f5, &r, 0, 0)) {
        Ps *p = r->f1c();
        FUN_005fd4f0(p, 0xc9b40128, pa);
        FUN_005fd4f0(p, 0x29b40134, pb);
        FUN_005fd4f0(p, 0x29b4013b, &m88);
        int *vec[3];
        vec[0] = 0; vec[1] = 0; vec[2] = 0;
        FUN_005ff510(p, 0x29b4013c, vec);
        int *b = vec[0];
        if ((((char *)vec[1] - (char *)b) & 0xfffffffc) == 0xc) {
            m9c = b[0];
            m98 = b[1];
            ma0 = b[2];
        }
        FUN_005fd4f0(p, 0x29b4013e, &ma4);
        Curve *c = ma8;
        if (c) {
            if (c->d) RZSTLFree(c->d);
            operator delete(c);
            ma8 = 0;
        }
        if (p->fc(0x29b4013d)) {
            Curve *n = (Curve *)operator new(0x10);
            if (n) n = n->FUN_007d0410();
            else n = 0;
            ma8 = n;
            n->FUN_005f4700(key, 0x29b4013d);
        }
        r->f8();
        if (vec[0]) RZSTLFree(vec[0]);
    }
}
#pragma code_seg()




