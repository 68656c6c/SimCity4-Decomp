#ifndef VP
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#endif
struct Vec_4BEDD0_004BEDD0 { unsigned *b; unsigned *e; unsigned *c; };
struct K_4BEDD0_004BEDD0 { int a, b, c; };
struct Ob_4BEDD0_004BEDD0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void *props(); };
struct Cfg_4BEDD0_004BEDD0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual int f24(); };
struct M10_4BEDD0_004BEDD0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void f27(int, Vec_4BEDD0_004BEDD0 *); };
struct M14_4BEDD0_004BEDD0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool f3(K_4BEDD0_004BEDD0 *, unsigned, Ob_4BEDD0_004BEDD0 **, int, int); };
struct M18_4BEDD0_004BEDD0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual bool f14(unsigned, K_4BEDD0_004BEDD0 *); };
char FUN_005fd390_004BEDD0(void *, unsigned, bool *);
void RZSTLFree(void *block);
struct cSC4LotConfigurationFilterMonopoly {
    char pad_u1[0xc];
    char off;
    char pad_u2[3];
    M10_4BEDD0_004BEDD0 *m10;
    M14_4BEDD0_004BEDD0 *m14;
    M18_4BEDD0_004BEDD0 *m18;
    bool IsLotConfigurationIncluded(Cfg_4BEDD0_004BEDD0 *cfg);
};
#pragma code_seg(".text$004BEDD0")
bool cSC4LotConfigurationFilterMonopoly::IsLotConfigurationIncluded(Cfg_4BEDD0_004BEDD0 *cfg)
{
    int id;
    {
        Ob_4BEDD0_004BEDD0 *ob;
        if (!off)
        {
            id = cfg->f24();
            if (id != 0)
            {
                Vec_4BEDD0_004BEDD0 v;
                v.b = 0;
                v.e = 0;
                v.c = 0;
                m10->f27(id, &v);
                int i = 0;
                int n = v.e - v.b;
                for (; i < n; i++)
                {
                    K_4BEDD0_004BEDD0 k;
                    unsigned a_7 = v.b[i];
                    k.a = 0;
                    k.b = 0;
                    k.c = 0;
                    bool found = false;
                    if (m18->f14(a_7, &k) && m14->f3(&k, 0xa52160f5, &ob, 0, 0))
                    {
                        FUN_005fd390_004BEDD0(ob->props(), 0x2781283f, &found);
                        ob->Release();
                    }
                    if (found)
                    {
                        if (!v.b)
                        {
                            return false;
                        }
                        RZSTLFree(v.b);
                        return false;
                    }
                }
                if (v.b)
                {
                    RZSTLFree(v.b);
                }
            }
        }
    }
    return true;
}
#pragma code_seg()


