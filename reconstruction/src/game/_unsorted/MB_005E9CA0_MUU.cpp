struct IU_005E9CA0_005E9CA0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
struct PH_005E9CA0_005E9CA0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Has(unsigned); };
struct Occ_005E9CA0_005E9CA0 { virtual bool QI(unsigned, void*);
    virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void vfn_0x14();
    virtual PH_005E9CA0_005E9CA0* Props();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual bool IsType(unsigned); };
char __cdecl FUN_005fd390_005E9CA0_005E9CA0(PH_005E9CA0_005E9CA0*, unsigned, bool*);
#pragma code_seg(".text$005E9CA0")
static __declspec(noinline) int FUN_005e9ca0_005E9CA0_005E9CA0(Occ_005E9CA0_005E9CA0* o)
{
    int lvl = 1;
    PH_005E9CA0_005E9CA0* ph = o->Props();
    IU_005E9CA0_005E9CA0* a = 0;
    if (o->QI(0x49c05b9f, &a))
    {
        lvl = 3;
    }
    IU_005E9CA0_005E9CA0* b = 0;
    if (o->QI(0xea0a5acf, &b))
    {
        lvl = 3;
    }
    if (ph->Has(0x49512a09))
    {
        lvl = 3;
    }
    IU_005E9CA0_005E9CA0* c = 0;
    if (o->QI(0xca16374f, &c))
    {
        lvl = 2;
    }
    IU_005E9CA0_005E9CA0* d = 0;
    if (o->QI(0xca15ed6b, &d))
    {
        lvl = 2;
    }
    if (o->IsType(0x4217) || o->IsType(0x4208) || o->IsType(0x421d))
    {
        lvl = 2;
    }
    if (ph->Has(0x8a15f1bd))
    {
        lvl = 2;
    }
    else
    {
        if (lvl == 1)
        {
            bool p1 = false;
            FUN_005fd390_005E9CA0_005E9CA0(ph, 0xcaa45672, &p1);
            bool p2 = false;
            FUN_005fd390_005E9CA0_005E9CA0(ph, 0xcaa45671, &p2);
            bool p3 = false;
            FUN_005fd390_005E9CA0_005E9CA0(ph, 0xcaa45670, &p3);
            if (p1)
            {
                lvl = 3;
            }
            if (p2)
            {
                lvl = 2;
            }
            if (!p3)
            {
                lvl = 1;
            }
        }
    }
    if (d)
    {
        d->Release();
    }
    if (c)
    {
        c->Release();
    }
    if (b)
    {
        b->Release();
    }
    if (a)
    {
        a->Release();
    }
    return lvl;
}
#pragma code_seg()
#pragma code_seg()







