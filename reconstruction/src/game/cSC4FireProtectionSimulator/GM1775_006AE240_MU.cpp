struct L6b_006AE240 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void s18(int, int); };
struct L6_006AE240 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void s5(unsigned, unsigned);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void s13(void *);
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void s17(int, int); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual L6b_006AE240 *s20(int); };
struct F6_006AE240 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60();
    virtual L6_006AE240 *Create(unsigned, unsigned); };
struct U6_006AE240 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void s6(unsigned); };
struct O6_006AE240 { int pad[9]; virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); O6_006AE240(); void Run(); void *operator new(unsigned n); };
struct R6_006AE240 {
    O6_006AE240 *p;
    R6_006AE240 &operator=(O6_006AE240 *q) { O6_006AE240 *o = p; if (q != o) { if (q) q->AddRef(); p = q; if (o) o->Release(); } return *this; }
};
extern U6_006AE240 *DAT_00b43d7c_006AE240;
struct M8_6_006AE240 { void Init(); };
struct cSC4FireProtectionSimulator_006AE240 {
    int f0, f4; M8_6_006AE240 m8; char pad_0xc[0x74 - 0xc]; F6_006AE240 *m74; int f78; L6_006AE240 *m7c; U6_006AE240 *m80; U6_006AE240 *m84;
    char pad_0x88[0xb0 - 0x88]; unsigned mb0; char pad_0xb4[0xc0 - 0xb4]; bool bc0; char pad_0xc1[0xcc - 0xc1]; U6_006AE240 *mcc; R6_006AE240 md0; char pad_0xd4[0xe4 - 0xd4]; int me4;
    bool Init();
    void Setup_006AE240();
};
#pragma code_seg(".text$006AE240")
bool cSC4FireProtectionSimulator_006AE240::Init()
{
    if (!bc0) {
        bc0 = true;
        mb0 = 0xea567bc3;
        Setup_006AE240();
        m8.Init();
        if (!m7c) {
            m7c = m74->Create(0x28f55a9f, 0x4a357b40);
            m7c->AddRef();
            m7c->s5(0x6a3ff01c, 0xaa4935fe);
            m7c->s13(&me4);
            m7c->s17(1, 1);
            m7c->s20(1)->s18(1, 0);
        }
        if (!mcc) {
            mcc = DAT_00b43d7c_006AE240;
            mcc->AddRef();
        }
        if (m80)
            m80->s6(0x49d5b8f9);
        if (m84)
            m84->s6(0x89d5b91a);
        if (!md0.p)
            md0 = new O6_006AE240;
        if (md0.p)
            md0.p->Run();
    }
    return true;
}
#pragma code_seg()
