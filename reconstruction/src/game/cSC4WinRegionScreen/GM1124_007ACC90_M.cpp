#include "SC4MessageIDs.h"
typedef unsigned unsigned uint;
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct U { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void Init(); };
struct Dir { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char Get(uint, uint, void*); };
struct Rc { int l, t, r, b; };
struct O3 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void s24(Rc*); };
struct O2 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual O3* s11(int); };
struct O1 { V16 V16 V1 V1 virtual O2* s34(); };
struct Qi { virtual void QI(uint, void*); };
struct Terr : U { U* FUN_007aace0(int, int); };
struct Cam : U { Cam* FUN_007ff930(); void FUN_00648f00(); };
struct Vc { int x, y, z; };
struct Cc : U {
  Cc* FUN_007cc990();
  void FUN_007cb9b0(int, int);
  void FUN_007cdaa0(float, float);
  void FUN_007cdb20(Vc*, Cam*);
  void FUN_007cd6e0(float);
};
struct Xo { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual int s3(); };
struct Rd { V1 virtual void AddRef(); virtual void Release(); virtual void Init(); V1 virtual void s5(int); virtual void s6(Xo*); virtual void s7(int); virtual int s8(); virtual int s9(); V1 V1 virtual void s12(int, int); V1 V1 virtual void s15(Cam*); V1 virtual void s17(Cc*); V4 V4 V4 V1 V1 virtual void s32(U*, int, int); V16 V4 V1 V1 virtual void s55(int);
  Rd* FUN_007c9b10(); };
struct Vw : U { Vw* FUN_007ac7d0(); };
struct Msg { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void s5(uint); Msg* FUN_009134d6(); };
struct Sink { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void s4(Msg*, int); };
extern O1* DAT_00b43c94;
extern Qi* DAT_00b43c9c;
extern U* DAT_00b43cf8;
extern int DAT_00b43dd8, DAT_00b43ddc;
extern Rd* DAT_00b43dd0;
extern U* DAT_00b43d1c;
extern Sink* DAT_00b43ccc;
Dir* __cdecl FUN_0090ddf1();
void* __cdecl FUN_009133da(uint);
__forceinline const int& mn(const int& a, const int& b) { return b < a ? b : a; }
__forceinline const int& mx(const int& a, const int& b) { return a < b ? b : a; }
#define RESET(pm) { U* q_ = *(U**)(pm); if (q_) { *(U**)(pm) = 0; q_->Release(); } }
struct Scr {
  V16 V16 V4 V4 V1 virtual int s41(); virtual int s42();
  char pad_0x4[0x158 - 4]; U* m158; U* m15c; Cam* m160; Cc* m164; Rd* m168; U* m16c; char pad_0x170[0x1a4 - 0x170]; int m1a4;
  char FUN_007ac1a0();
  void InitApplicationServices();
};
#pragma code_seg(".text$007ACC90")
void Scr::InitApplicationServices()
{
    Xo *x;
    Rc rc;
    Vc vc;
    Dir* d = FUN_0090ddf1();
    int mw;
    RESET(&m158);
    d->Get(0xa9c73857, 0x86ad10ed, &m158);
    m158->Init();
    DAT_00b43c94->s34()->s11(m1a4)->s24(&rc);
    {
        mw = mn(rc.r - rc.l + 1, 32) * 64 / 4;
        int mh = mn(rc.b - rc.t + 1, 32) * 64 / 4;
        {
            U* n;
            void* m = operator new(0x28);
            if (m)
            {
                n = ((Terr*)m)->FUN_007aace0(mw, mh);
            }
            else
            {
                n = 0;
            }
            U* old = m16c;
            if (n != old)
            {
                if (n)
                {
                    n->AddRef();
                }
                m16c = n;
                if (old)
                {
                    old->Release();
                }
            }
        }
        m16c->Init();
        DAT_00b43cf8 = m16c;
        Cam** pc = &m160;
        if (!*pc)
        {
            d = FUN_0090ddf1();
            RESET(pc);
            if (!d->Get(0xe9c6262a, 0xe9c6262a, pc))
            {
                Cam* n;
                void* m = operator new(0x1a8);
                if (m)
                {
                    n = ((Cam*)m)->FUN_007ff930();
                }
                else
                {
                    n = 0;
                }
                Cam* old = *pc;
                if (n != old)
                {
                    if (n)
                    {
                        n->AddRef();
                    }
                    *pc = n;
                    if (old)
                    {
                        old->Release();
                    }
                }
            }
        }
        (*pc)->FUN_00648f00();
        Cc** pk = &m164;
        if (!*pk)
        {
            d = FUN_0090ddf1();
            RESET(pk);
            if (!d->Get(0xc9c628ec, 0xc9c628ec, pk))
            {
                Cc* n;
                void* m = operator new(0x160);
                if (m)
                {
                    n = ((Cc*)m)->FUN_007cc990();
                }
                else
                {
                    n = 0;
                }
                Cc* old = *pk;
                if (n != old)
                {
                    if (!n == 0)
                    {
                        n->AddRef();
                    }
                    *pk = n;
                    if (old)
                    {
                        old->Release();
                    }
                }
            }
        }
        {
            Cc* k = *pk;
            int a_11 = s42();
            k->FUN_007cb9b0(s41(), a_11);
        }
        (*pk)->FUN_007cdaa0((float)((rc.r - rc.l + 1) << 10), (float)((rc.b - rc.t + 1) << 10));
        *(float*)&vc.x = 512.0f;
        *(float*)&vc.y = 0.0f;
        *(float*)&vc.z = 512.0;
        (*pk)->FUN_007cdb20(&vc, *pc);
        {
            x = 0;
            DAT_00b43c9c->QI(0xc47b747c, &x);
            {
                Rd* n = 0;
                void* m = operator new(0x2e8);
                if (m)
                {
                    n = ((Rd*)m)->FUN_007c9b10();
                }
                Rd* old = m168;
                if (n != old)
                {
                    if (n)
                    {
                        n->AddRef();
                    }
                    m168 = n;
                    if (old)
                    {
                        old->Release();
                    }
                }
            }
            m168->s6(x);
            {
                Rd* t = m168;
                t->s12(s41(), s42());
            }
            {
                Rd* t = m168;
                t->s7(x->s3());
            }
            m168->s15(m160);
            m168->s17(*pk);
            m168->s55(1);
            const int a_106 = (mw + 63) / 64;
            const int a_70 = (mh + 63) / 64;
            Rd* c_139 = m168;
            c_139->s5(mx((mx(a_106, a_70)), 1));
            m168->Init();
            {
                Vw* n;
                void* m = operator new(0x14);
                if (m)
                {
                    n = ((Vw*)m)->FUN_007ac7d0();
                }
                else
                {
                    n = 0;
                }
                Rd* t = m168;
                if (n)
                {
                    n->AddRef();
                }
                t->s32(n, 0, 0);
                if (n)
                {
                    n->Release();
                }
            }
            (*pk)->FUN_007cd6e0(0.25f);
            DAT_00b43dd8 = m168->s8();
            DAT_00b43ddc = m168->s9();
            DAT_00b43dd0 = m168;
            FUN_007ac1a0();
            d = FUN_0090ddf1();
            U** ph = &m15c;
            RESET(ph);
            d->Get(0x49822f75, 0xc97cf5cd, ph);
            (*ph)->Init();
            DAT_00b43d1c = *ph;
            Sink* sk = DAT_00b43ccc;
            if (sk)
            {
                Msg* m1;
                void* m = FUN_009133da(0x2c);
                if (m)
                {
                    m1 = ((Msg*)m)->FUN_009134d6();
                }
                else
                {
                    m1 = 0;
                }
                if (m1)
                {
                    m1->AddRef();
                }
                m1->s5(kSC4MessagePostAppServicesInit);
                sk->s4(m1, 0);
                Msg* m2;
                m = FUN_009133da(0x2c);
                if (m)
                {
                    m2 = ((Msg*)m)->FUN_009134d6();
                }
                else
                {
                    m2 = 0;
                }
                if (m2)
                {
                    m2->AddRef();
                }
                m2->s5(kSC4MessagePostAppServicesInitComplete);
                sk->s4(m2, 0);
                m2->Release();
                m1->Release();
            }
            done:
            if (x)
            {
                x->Release();
            }
        }
    }
}
#pragma code_seg()



