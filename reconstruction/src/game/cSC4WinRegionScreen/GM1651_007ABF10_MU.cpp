#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct B745_007ABF10 { unsigned char c; };
struct Pair745_007ABF10 { B745_007ABF10 a; B745_007ABF10 b; };
struct Clouds745_007ABF10 { void FUN_007a98c0(B745_007ABF10, B745_007ABF10); };
struct Val2745_007ABF10 { V64 V16 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1    V1 V1 V1 virtual Pair745_007ABF10 *f95(); };
struct Val745_007ABF10 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual Val2745_007ABF10 *f5(); };
struct Props745_007ABF10 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual Val745_007ABF10 *f9(unsigned); };
struct Cfg745_007ABF10 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual Props745_007ABF10 *f7(); };
struct Cfg2745_007ABF10 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
struct Res745_007ABF10 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char f3(unsigned *, unsigned, Cfg745_007ABF10 **, int, int); };
extern Res745_007ABF10 *DAT_00b43ca8_007ABF10;
extern int DAT_00b4e1c8, DAT_00b4e1c4, DAT_00b4e1c0, DAT_00b217b0, DAT_00b217b4_007ABF10;
extern char DAT_00b4e1cc_007ABF10;
void FUN_005fd480_007ABF10(Props745_007ABF10 *, unsigned, void *);
char FUN_005fd4f0_007ABF10(Props745_007ABF10 *, unsigned, void *);
char FUN_005fd450_007ABF10(Props745_007ABF10 *, unsigned, void *);
char FUN_005fd3c0_007ABF10(Props745_007ABF10 *, unsigned, void *);
struct Region745_007ABF10 {
    char unknown_0x00[0xe0]; char *fe0; Clouds745_007ABF10 *fe4; char pad_0xe8[0x174 - 0xe8]; char *f174;
    char pad_0x178[0x198 - 0x178]; int f198; int f19c; char pad4; unsigned char f1a1; unsigned char f1a2;
    char pad_0x1a3[0x1b0 - 0x1a3]; int f1b0; int f1b4; char pad_0x1b8[0x1ec - 0x1b8]; int f1ec; int f1f0;
    void ReadTunableValues();
};
#pragma code_seg(".text$007ABF10")
void Region745_007ABF10::ReadTunableValues()
{
    unsigned key[3];
    Cfg745_007ABF10 *cfg;
    key[0] = 0x6534284a;
    key[1] = 0x690f693f;
    key[2] = 0xaa383bfe;
    if (DAT_00b43ca8_007ABF10->f3(key, 0xa52160f5, &cfg, 0, 0))
    {
        Props745_007ABF10 *pr = cfg->f7();
        if (f174)
        {
            FUN_005fd480_007ABF10(pr, 0xca383ca4, f174 + 0x110);
            FUN_005fd480_007ABF10(pr, 0xca383ca3, f174 + 0x114);
            FUN_005fd4f0_007ABF10(pr, 0xca383ca7, f174 + 0x11c);
        }
        FUN_005fd450_007ABF10(pr, 0xca383ca5, &f198);
        FUN_005fd450_007ABF10(pr, 0xca383ca6, &f19c);
        DAT_00b4e1cc_007ABF10 = 1;
        FUN_005fd480_007ABF10(pr, 0xca383ca8, &DAT_00b4e1c8);
        FUN_005fd480_007ABF10(pr, 0xca383ca9, &DAT_00b4e1c4);
        FUN_005fd480_007ABF10(pr, 0xca383caa, &DAT_00b4e1c0);
        int *pa = &f1b0;
        FUN_005fd480_007ABF10(pr, 0xca383cab, pa);
        int *pb = &f1b4;
        FUN_005fd480_007ABF10(pr, 0xca383cac, pb);
        unsigned char *b1 = &f1a1;
        FUN_005fd3c0_007ABF10(pr, 0xca383cad, b1);
        unsigned char *b2 = &f1a2;
        FUN_005fd3c0_007ABF10(pr, 0xca383cae, b2);
        DAT_00b217b0 = *b1;
        DAT_00b217b4_007ABF10 = *b2;
        FUN_005fd4f0_007ABF10(pr, 0xca383caf, &f1f0);
        FUN_005fd4f0_007ABF10(pr, 0xca383cb0, &f1ec);
        Val745_007ABF10 *v = pr->f9(0xca383cb1);
        if (v)
        {
            Pair745_007ABF10 pair = *v->f5()->f95();
            if (fe4)
            {
                fe4->FUN_007a98c0(pair.a, pair.b);
            }
        }
        char *c = fe0;
        if (c)
        {
            int bb = *pb;
            *(int *)(c + 0xf8) = *pa;
            *(int *)(c + 0xfc) = bb;
        }
        ((Cfg2745_007ABF10 *)cfg)->Release();
    }
}
#pragma code_seg()


