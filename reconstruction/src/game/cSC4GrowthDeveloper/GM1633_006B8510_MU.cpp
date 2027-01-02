#include "SC4MessageIDs.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
template <class T> struct W_prmw_006B8510 { T v; W_prmw_006B8510() {} W_prmw_006B8510(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_006B8510 &operator=(T x) { v = x; return *this; } };
struct Unk_006B8510 { virtual void vfn_0x00(); virtual void AddRef(); };
struct City_006B8510 { V1 virtual void AddRef(); V16 V16 virtual Unk_006B8510* f88(); };
struct Prop_006B8510 { virtual void vfn_0x00(); virtual void AddRef(); };
struct Grid_006B8510 { virtual void vfn_0x00(); virtual void AddRef(); virtual void vfn_0x08(); virtual void Init(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void f18(unsigned);
    virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void f24(int); };
struct Msg_006B8510 { virtual void vfn_0x00(); virtual void AddRef(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void f14(void*, unsigned); };
struct Str_006B8510 { char b[20]; void FUN_00408480(const char*); void FUN_00414250(); };
struct Reg_006B8510 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void f4c(void*, int, Str_006B8510*, int); };
struct G1_006B8510 { Grid_006B8510* FUN_0045ddb0_006B8510(unsigned); };
struct G2_006B8510 { Grid_006B8510* FUN_0045e410_006B8510(unsigned); };
struct G3_006B8510 { Grid_006B8510* FUN_0045f9b0_006B8510(unsigned); };
struct SI_006B8510 { void* FUN_0060ce90(); };
extern City_006B8510* DAT_00b43cec_006B8510;
extern Unk_006B8510* DAT_00b43d68_006B8510;
extern Unk_006B8510* DAT_00b43d14_006B8510;
extern Unk_006B8510* DAT_00b43d88_006B8510;
extern Unk_006B8510* DAT_00b43da8_006B8510;
extern Msg_006B8510* DAT_00b43ccc_006B8510;
extern Reg_006B8510* DAT_00b43d5c_006B8510;
extern char DAT_00b49070_006B8510;
char FUN_005fd480_006B8510(Prop_006B8510*, int, int*);
struct Dev_006B8510 {
    char pad_u1[0xc]; char mc; char pad_u2[7];
    City_006B8510* m14; Msg_006B8510* m18; Unk_006B8510* m1c; Unk_006B8510* m20; Unk_006B8510* m24; Unk_006B8510* m28; Unk_006B8510* m2c; Prop_006B8510* m30;
    char pad_0x34[0x10]; W_prmw_006B8510<unsigned char> m44; char pad_0x45[0xcc - 0x45];
    W_prmw_006B8510<int> mcc; char pad_0xd0[4]; int md4; char pad_0xd8[4]; void* mdc; char pad_0xe0[0x10c - 0xe0];
    Grid_006B8510* m10c; Grid_006B8510* m110; Grid_006B8510* m114; Grid_006B8510* m118; Grid_006B8510* m11c; Grid_006B8510* m120;
    char FUN_006b78b0_006B8510();
    char Init(Prop_006B8510* a);
};
#define GRID_006B8510(M, T, CT, OFF) \
    if (!M) { \
        void* mem = operator new(0x44); \
        Grid_006B8510* g = mem ? ((T*)mem)->CT(0x49b9e600) : 0; \
        M = g; \
        g->AddRef(); \
        M->Init(); \
        M->f24(m44); \
        M->f18(mcc + OFF); \
    }
#pragma code_seg(".text$006B8510")
char Dev_006B8510::Init(Prop_006B8510* a)
{
    int v;
    Unk_006B8510 *c_79;
    Str_006B8510 c_11;
    if (!mc)
    {
        if (!DAT_00b49070_006B8510)
        {
            DAT_00b49070_006B8510 = 1;
        }
        if (!m14)
        {
            m14 = DAT_00b43cec_006B8510;
            if (!m14)
            {
                goto fail;
            }
            m14->AddRef();
        }
        if (m1c == 0)
        {
            m1c = DAT_00b43d68_006B8510; Unk_006B8510* p = m1c;
            if (!p)
            {
                goto fail;
            }
            p->AddRef();
        }
        if (!m24)
        {
            Unk_006B8510* p = DAT_00b43cec_006B8510->f88();
            m24 = p;
            if (!p)
            {
                goto fail;
            }
            p->AddRef();
        }
        if (!m2c)
        {
            m2c = DAT_00b43d14_006B8510; Unk_006B8510* p = m2c;
            if (!p)
            {
                goto fail;
            }
            p->AddRef();
        }
        if (!m20)
        {
            m20 = DAT_00b43d88_006B8510; Unk_006B8510* p = m20;
            if (!p)
            {
                goto fail;
            }
            p->AddRef();
        }
        if (!m28)
        {
            m28 = DAT_00b43da8_006B8510; Unk_006B8510* p = m28;
            if (!p)
            {
                goto fail;
            }
            p->AddRef();
        }
        m30 = a;
        a->AddRef();
        if (FUN_005fd480_006B8510(m30, 0x21, (&v)))
        {
            mcc = v;
        }
        GRID_006B8510(m10c, G1_006B8510, FUN_0045ddb0_006B8510, 0x1000000)
        GRID_006B8510(m110, G2_006B8510, FUN_0045e410_006B8510, 0x2100000)
        GRID_006B8510(m114, G2_006B8510, FUN_0045e410_006B8510, 0x2000000)
        GRID_006B8510(m118, G2_006B8510, FUN_0045e410_006B8510, 0x3000000)
        GRID_006B8510(m11c, G3_006B8510, FUN_0045f9b0_006B8510, 0x5000000)
        GRID_006B8510(m120, G3_006B8510, FUN_0045f9b0_006B8510, 0x6000000)
        md4 = 0;
        if (!mdc)
        {
            void* mem = operator new(0x20);
            mdc = mem ? ((SI_006B8510*)mem)->FUN_0060ce90() : 0;
        }
        FUN_006b78b0_006B8510();
        if (!(m18))
        {
            {
                Msg_006B8510* p = DAT_00b43ccc_006B8510;
                m18 = p;
                if (p)
                {
                    p->AddRef();
                }
                else
                {
                    goto fail;
                }
            }
            {
                void* t = (char*)this + 4;
                m18->f14(t, 0xe8bda2e7);
                m18->f14(t, kSC4MessageZoningChange);
            }
        }
        Reg_006B8510* d = DAT_00b43d5c_006B8510;
        if (!d)
        {
            fail:
            return 0;
        }
        {
            Str_006B8510 s;
            s.FUN_00408480("cSC4GrowthDeveloper");
            void* t2 = (char*)this + 4;
            d->f4c(t2, 0xa, &s, 2);
            c_11 = s;
            {
                d->f4c(t2, 4, (&s), 2);
            }
            mc = 1;
            s.FUN_00414250();
        }
    }
    return 1;
}
#pragma code_seg()


