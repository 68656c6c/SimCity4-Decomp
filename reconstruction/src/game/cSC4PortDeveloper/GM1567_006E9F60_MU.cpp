#include "SC4MessageIDs.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
template <class T> struct W_prmw_006E9F60 { T v; W_prmw_006E9F60() {} W_prmw_006E9F60(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_006E9F60 &operator=(T x) { v = x; return *this; } };
struct R6e_006E9F60 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void Unreg(void*, unsigned); };
struct X6e_006E9F60 { virtual void vfn_0x00(); virtual void AddRef(); };
struct M6e_006E9F60 { virtual void vfn_0x00(); virtual void Lock(); virtual void Unlock();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual X6e_006E9F60* Get(int, int, int); };
struct Item6e_006E9F60 { virtual void Del(int); char unknown_0x04[8]; char f0c; W_prmw_006E9F60<char> pad1; short f0e; short f10; char unknown_0x12[0xe]; X6e_006E9F60* f20; };
struct Node6e_006E9F60 { Node6e_006E9F60* next; Node6e_006E9F60* prev; Item6e_006E9F60* val; };
struct Reg6e_006E9F60 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void Remove(void*); };
struct Sim6e_006E9F60 { V16 V16 V16 V1 V1 virtual Reg6e_006E9F60* GetReg(); };
extern M6e_006E9F60* DAT_00b43d08_006E9F60;
extern Sim6e_006E9F60* DAT_00b43cec_006E9F60;
void* FUN_009eeb70_006E9F60(void*, const void*, unsigned);
void RZSTLFree(void *block);
__forceinline Item6e_006E9F60** Copy6e_006E9F60(Item6e_006E9F60** first, Item6e_006E9F60** last, Item6e_006E9F60** dst)
{
  if (last == first) return dst;
  unsigned n = (char*)last - (char*)first;
  return (Item6e_006E9F60**)((char*)FUN_009eeb70_006E9F60(dst, first, n) + n);
}
struct Self6e_006E9F60 {
  int pad0; char sub4[9]; char f0d; char unknown_0x0e[0xe];
  R6e_006E9F60* f1c; R6e_006E9F60* f20; R6e_006E9F60* f24; R6e_006E9F60* f28; R6e_006E9F60* f2c; char unknown_0x30[0x14];
  Node6e_006E9F60* f44; Item6e_006E9F60** f48; Item6e_006E9F60** f4c;
  char Shutdown();
};
#pragma code_seg(".text$006E9F60")
char Self6e_006E9F60::Shutdown()
{
    X6e_006E9F60 *c_397;
    M6e_006E9F60 *c_595;
    {
        R6e_006E9F60 *pm_f24;
        {
            Reg6e_006E9F60 *c_361;
            Item6e_006E9F60 *it;
            {
                X6e_006E9F60 *c_77;
                Item6e_006E9F60 *c_758;
                Node6e_006E9F60 *c_890;
                {
                    R6e_006E9F60 *c_701;
                    {
                        Reg6e_006E9F60 *r;
                        {
                            char *ps_f0c;
                            {
                                Node6e_006E9F60 *q;
                                if (f0d)
                                {
                                    {
                                        {
                                            M6e_006E9F60 *m;
                                            f0d = 0;
                                            if (f1c)
                                            {
                                                f1c->Unreg(sub4, 0xe8bda2e7);
                                                f1c->Unreg(sub4, kSC4MessagePostCityInit);
                                                f1c->Unreg(sub4, kSC4MessageInsertOccupant);
                                                f1c->Release();
                                                f1c = 0;
                                            }
                                            for (Node6e_006E9F60* n = f44->next; n != f44; n = n->next)
                                            {
                                                c_758 = it;
                                                it = ((n->val));
                                                if (it->f0c != 0)
                                                {
                                                    {
                                                        c_595 = m;
                                                        m = DAT_00b43d08_006E9F60;
                                                        {
                                                            m->Lock();
                                                            {
                                                                c_77 = (m->Get(it->f0e, it->f10, 1));
                                                                c_397 = it->f20;
                                                                *(&it->f20) = c_77;
                                                                if (c_77 != 0)
                                                                {
                                                                    c_77->AddRef();
                                                                }
                                                            }
                                                            m->Unlock();
                                                        }
                                                    }
                                                    {
                                                        ps_f0c = &it->f0c;
                                                        *ps_f0c = 0;
                                                    }
                                                }
                                                it->Del(1);
                                            }
                                        }
                                        {
                                            q = (f44->next);
                                            while (q != f44)
                                            {
                                                Node6e_006E9F60 *d = q; q = (q->next);
                                                {
                                                    RZSTLFree(d);
                                                }
                                            }
                                        }
                                        c_890 = f44;
                                        *(&f44->next) = c_890;
                                        Node6e_006E9F60* c_163 = f44->prev;
                                        {
                                            Node6e_006E9F60* c_1166 = f44;
                                            {
                                                Node6e_006E9F60* c_476 = *(Node6e_006E9F60* *)&f44;
                                                *(&c_476->prev) = c_476;
                                            }
                                        }
                                        Item6e_006E9F60** p = f48;
                                        if (p != f4c)
                                        {
                                            do
                                            {
                                                if (*p)
                                                {
                                                    (*p)->Del(1);
                                                }
                                                ++p;
                                            }
                                            while (p != f4c);
                                        }
                                        f4c = Copy6e_006E9F60(f4c, f4c, f48);
                                        R6e_006E9F60 *& pm_f2c = f2c;
                                        if (pm_f2c)
                                        {
                                            {
                                                pm_f2c->Release();
                                                f2c = 0;
                                            }
                                        }
                                        pm_f24 = f24;
                                        if (pm_f24)
                                        {
                                            {
                                                pm_f24->Release();
                                                f24 = 0;
                                            }
                                        }
                                    }
                                    if (f20)
                                    {
                                        f20->Release();
                                        f20 = 0;
                                    }
                                    if (!f28 == 0)
                                    {
                                        R6e_006E9F60* c_870 = f28;
                                        c_870->Release();
                                        c_701 = c_870;
                                        f28 = 0;
                                    }
                                    Reg6e_006E9F60* c_1124 = r;
                                    r = DAT_00b43cec_006E9F60->GetReg();
                                    c_361 = r;
                                    if (c_361)
                                    {
                                        c_361->Remove(sub4);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 1;
}
#pragma code_seg()
