#include "SC4MessageIDs.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
template <class T> struct W_prmw_0042E020 { T v; W_prmw_0042E020() {} W_prmw_0042E020(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_0042E020 &operator=(T x) { v = x; return *this; } };
struct In42E_0042E020 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void S8(int *o); };
struct Oc42E_0042E020 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual In42E_0042E020 *S3(); };
struct Zn42E_0042E020 {
    V1
    virtual void AddRef();
    virtual void Release();
    V16 V1 V1
    virtual void S21(int *a, int *b);
    V16 V1 V1 V1
    virtual int S41();
};
struct Mg42E_0042E020 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual Zn42E_0042E020 *S14(In42E_0042E020 *i); };
struct Yy42E_0042E020 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual unsigned char S7(int a, int b); };
struct Tt42E_0042E020 {
    V16 V16 V4 V1
    virtual float S37(unsigned char a, int b, int c);
    virtual float S38(int a, int b, int c);
    V1 V1
    virtual Yy42E_0042E020 *S41();
};
struct Mm42E_0042E020 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void S5(unsigned t); char pad_[0x28]; Mm42E_0042E020(); void *operator new(unsigned n); };
struct Dp42E_0042E020 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void S3(Mm42E_0042E020 *m); };
struct Rf42E_0042E020 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
struct Lc42E_0042E020 {
    Rf42E_0042E020 *p;
    char unknown_0x04[0x24];
    void Ctor();
    int SetByOccupant(In42E_0042E020 *i);
    void SetByCommute();
    __forceinline void Dtor() { if (p) p->Release(); }
};
struct Ds42E_0042E020 {
    char unknown_0x00[0x10];
    W_prmw_0042E020<char> m10;
    long Init();
    long SetDefaultDestination(Lc42E_0042E020 *l);
    unsigned char SetCurrentCommuteDestination(Lc42E_0042E020 *l, int a);
    unsigned CheckFlags(int f);
};
struct Ow42E_0042E020 {
    unsigned char ResetAdvisorState();
    char DispatchCommute();
    void UpdateJobTitle();
};
extern "C" Mg42E_0042E020 *DAT_00b43d08_0042E020;
extern "C" Tt42E_0042E020 *DAT_00b43da4_0042E020;
extern "C" Dp42E_0042E020 *DAT_00b43ccc_0042E020;
struct Si42E_0042E020 {
    V16 V16 V16 V4 V4 V1
    virtual void S57_0042E020(int a);
    virtual void S58_0042E020(bool a);
    char pad_u1[4];
    int m08;
    Oc42E_0042E020 *m0c;
    int m10, m14;
    int m18[3];
    Zn42E_0042E020 *m24;
    char pad_0x28[0x2c];
    W_prmw_0042E020<int> m54;
    char pad_0x58[0x18];
    W_prmw_0042E020<unsigned char> m70;
    char pad_0x71[0x53];
    float mc4, mc8;
    char pad_0xcc[0x24];
    int a[6];
    int b[6];
    char pad_0x120[0x34];
    Ds42E_0042E020 *m154;
    W_prmw_0042E020<char> m158;
    void SetResidence(Oc42E_0042E020 *o);
};
#pragma code_seg(".text$0042E020")
void Si42E_0042E020::SetResidence(Oc42E_0042E020 *o)
{
    int a_204;
    Tt42E_0042E020 *t;
    {
        Oc42E_0042E020 *old = m0c;
        if (o != old)
        {
            if (o)
            {
                o->AddRef();
            }
            m0c = o;
            if (old)
            {
                old->Release();
            }
        }
    }
    if (o)
    {
        Zn42E_0042E020 *c_245;
        unsigned char c;
        m0c->S3()->S8(m18);
        Mg42E_0042E020 *mg;
        mg = DAT_00b43d08_0042E020;
        Zn42E_0042E020 *z = mg->S14(m0c->S3());
        Zn42E_0042E020 *oz = m24;
        c_245 = z;
        if (c_245 != oz)
        {
            if (z)
            {
                z->AddRef();
            }
            m24 = z;
            if (oz)
            {
                oz->Release();
            }
        }
        if (0 == !m24)
        {
            int *pz = &m14;
            {
                int *px = &m10;
                Lc42E_0042E020 loc;
                m24->S21(px, pz);
                if (0 == m08)
                {
                    m154->Init();
                    S57_0042E020(0);
                    S58_0042E020(0);
                }
                loc.Ctor();
                loc.SetByOccupant(o->S3());
                Lc42E_0042E020 c_308 = loc;
                m154->SetDefaultDestination(&loc);
                if (m08 == 0)
                {
                    ((Ow42E_0042E020 *)((char *)this - 0xb8))->ResetAdvisorState();
                    m08 = 2;
                    {
                        t = DAT_00b43da4_0042E020;
                        c = t->S41()->S7(*px, *pz);
                        m70 = c;
                        if (c < 0x12)
                        {
                            m70 = 0x12;
                        }
                        m08 = 1;
                        {
                            long r = m24->S41();
                            {
                                unsigned a_38 = *px;
                                a_204 = m54 = r;
                                mc4 = t->S37(a_38, *pz, a_204);
                            }
                        }
                        mc8 = t->S38(*px, *pz, m54);
                    }
                    int * c_258 = a;
                    c_258[0] = *(int *)&mc4;
                    c_258[1] = *(int *)&mc4;
                    c_258[2] = *(int *)&mc4;
                    c_258[3] = *(int *)&mc4;
                    c_258[4] = *(int *)&mc4;
                    c_258[5] = *(int *)&mc4;
                    int * c_573 = b;
                    c_573[0] = *(int *)&mc8;
                    int * c_104;
                    c_104 = b;
                    c_104[1] = *(int *)&mc8;
                    c_104[2] = *(int *)&mc8;
                    c_104[3] = *(int *)&mc8;
                    c_104[4] = *(int *)&mc8;
                    c_104[5] = *(int *)&mc8;
                    {
                        Mm42E_0042E020 *msg;
                        msg = new Mm42E_0042E020;
                        if (msg)
                        {
                            msg->AddRef();
                        }
                        msg->S5(kSC4MessageMySims_MySimsChanged);
                        DAT_00b43ccc_0042E020->S3(msg);
                        msg->Release();
                    }
                    {
                        Lc42E_0042E020 l2;
                        l2.Ctor();
                        l2.SetByCommute();
                        m154->SetCurrentCommuteDestination(&l2, 1);
                        l2.Dtor();
                    }
                    ((Ow42E_0042E020 *)((char *)this - 0xb8))->DispatchCommute();
                    W_prmw_0042E020<char> *ps_m10 = &m154->m10;
                    *ps_m10 = 1;
                }
                else
                {
                    if (!(0 == m0c))
                    {
                        m158 = m154->CheckFlags(0x100);
                    }
                }
                ((Ow42E_0042E020 *)((char *)this - 0xb8))->UpdateJobTitle();
                loc.Dtor();
            }
        }
    }
}
#pragma code_seg()
