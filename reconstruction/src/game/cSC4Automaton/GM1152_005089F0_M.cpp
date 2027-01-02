#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct I5089G {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual char B15(); virtual void vfn_0x40(); virtual char A17(); };
struct I5089It {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual int B11(); virtual int A12(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void Upd(float); };
extern I5089G *DAT_00b43d5c;
struct C5089 {
    V64 V16 V16 V4 V1 V1 virtual void F102(int, int);
    char pad_0x4[0x110 - 4];
    I5089It **b, **e;
    char pad_0x118[0x188 - 0x118];
    void **lst;
    char pad_0x18c[0x1c0 - 0x18c];
    float t;
    char UpdateAnimation(float dt);
};
#pragma code_seg(".text$005089F0")
char C5089::UpdateAnimation(float dt)
{
    if (DAT_00b43d5c->A17() || !DAT_00b43d5c->B15())
    {
        for (I5089It **p = b; p != e; p++)
        {
            if (*p)
            {
                (*p)->Upd(dt);
            }
        }
        if (*lst != (void *)lst && b != e)
        {
            I5089It **const &rb = b;
            I5089It *it = *rb;
            long n = it->A12() - 1;
            if (it->B11() >= n)
            {
                F102(1, 0);
            }
        }
        t = dt + t;
    }
    return 1;
}
#pragma code_seg()






