#ifndef VP
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#endif
struct O_7A93E0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual float f12(); virtual void vfn_0x34(); virtual float f14(); virtual float f15(); };
struct M_7A93E0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual O_7A93E0 *get(int, int); };
extern M_7A93E0 *DAT_00b43d74;
struct S_7A93E0 {
    char pad_u1[0xe0];
    int ids[16];
    int n;
    int a;
    int b;
    int c;
    bool FUN_007a93e0();
};
#pragma code_seg(".text$007A93E0")
bool S_7A93E0::FUN_007a93e0()
{
    M_7A93E0 *m = DAT_00b43d74;
    if (!m)
    {
        return false;
    }
    int oa = a;
    int ob = b;
    int oc = c;
    a = 0;
    b = 0;
    c = 0;
    for (int i = 0; i < n; i++)
    {
        if (ids[i] > 0)
        {
            O_7A93E0 *o = m->get(ids[i], 0x20000);
            if (o)
            {
                a = (int)(o->f15() + a);
                b = (int)(o->f14() + b);
                c = (int)(o->f12() + c);
            }
        }
    }
    return oa == a && ob == b && oc == c ? 0 : 1;
}
#pragma code_seg()
