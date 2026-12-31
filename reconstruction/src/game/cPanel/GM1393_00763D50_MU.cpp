#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
typedef unsigned int uint;
struct IDept_00763D50 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual float* rate(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual long long amount(); };
struct IBudget_00763D50 {
    virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual long long s6();
        virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
        virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
        virtual void vfn_0x3c();
        virtual long long s16(); virtual long long s17();
        virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
        virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
        virtual void vfn_0x68(); virtual void vfn_0x6c();
        virtual IDept_00763D50* dept(int);
};
struct ISim_00763D50 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual long long s22(); };
struct IBudSim_00763D50 { V16 V16 V16 V4 virtual IBudget_00763D50* s52(); };
struct IC88_00763D50 { V16 V16 V16 V4 V4 V4 V4 V4 virtual void s68(int, int); };
struct IC0c_00763D50 { V16 V16 V1 V1 virtual IC88_00763D50* s34(int); };
struct IC10_00763D50 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual IC0c_00763D50* s3(); };
extern "C" IBudSim_00763D50* DAT_00b43cec_00763D50;
extern "C" ISim_00763D50* DAT_00b43d90_00763D50;
struct Ent_00763D50 { int id; int p4[3]; int pct; int p14; long long amt; char flag; char pad_0x21[7]; };
extern "C" Ent_00763D50 DAT_00b0d8b8_00763D50[];
struct cPanel_00763D50 {
    char pad_0x0[0x10];
    IC10_00763D50* m10;
    IBudget_00763D50* m14;
    char pad_0x18[8];
    long long m20;
    void FUN_00763cb0_00763D50(Ent_00763D50*);
    void FUN_007639d0_00763D50(int, long long);
    long FUN_00763a70_00763D50();
    void F();
};
#pragma code_seg(".text$00763D50")
void cPanel_00763D50::F()
{
    IBudget_00763D50* nb = DAT_00b43cec_00763D50->s52();
    IBudget_00763D50* old = m14;
    if (nb != old)
    {
        if (nb)
        {
            nb->AddRef();
        }
        m14 = nb;
        if (old)
        {
            old->Release();
        }
    }
    m20 = DAT_00b43d90_00763D50->s22();
    for (int i = 0; i < 7; i++)
    {
        Ent_00763D50* e = &DAT_00b0d8b8_00763D50[i];
        IDept_00763D50* d = m14->dept(e->id);
        long long a = d->amount();
        float* fr = d->rate();
        e->flag = 0;
        e->pct = (int)(*fr * 100.0f);
        e->amt = (long long)((float)a * *fr);
        FUN_00763cb0_00763D50(e);
    }
    if (m14)
    {
        FUN_007639d0_00763D50(0x246, m14->s6());
        FUN_007639d0_00763D50(0x240, m14->s16());
        FUN_007639d0_00763D50(0x241, m14->s17());
    }
    else
    {
        FUN_007639d0_00763D50(0x246, (long long)0);
        FUN_007639d0_00763D50(0x240, (long long)0);
        FUN_007639d0_00763D50(0x241, (long long)0);
    }
    FUN_007639d0_00763D50(0x229, m20);
    FUN_007639d0_00763D50(0x230, m20 * 12);
    FUN_00763a70_00763D50();
    m10->s3()->s34(0x101)->s68(2, 0);
}
#pragma code_seg()




