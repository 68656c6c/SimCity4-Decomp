#include "SC4MessageIDs.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct U650_0075C420 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); };
struct Terr650_0075C420 : U650_0075C420 { V4 virtual int v1c(); virtual int v20(); V16 V16 V1 virtual int va8(); };
struct Cfg650_0075C420 { char a; char b; };
struct App650_0075C420 : U650_0075C420 {
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void vfn_0x7c(); virtual void vfn_0x80();
    virtual U650_0075C420* v84();
    virtual void vfn_0x88(); virtual void vfn_0x8c();
    virtual U650_0075C420* v90(); };
struct Sel650_0075C420 : U650_0075C420 { Sel650_0075C420* ctor(); char init(Terr650_0075C420*); };
struct Rip650_0075C420 : U650_0075C420 { Rip650_0075C420* ctor(); char init(); };
struct Ov650_0075C420 : U650_0075C420 { Ov650_0075C420* ctor(); void init(void*, int, int); };
struct Post650_0075C420 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void v14(void*, unsigned); };
struct Rend650_0075C420 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual void v80(void*, int, int); };
struct Sec650_0075C420 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual void v34(void*); };
struct Reg650_0075C420 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void v14(unsigned, void*); };
struct Tex650_0075C420 { void f8090e0(); };
struct T80_0075C420 { char pad_u1[0x80]; T80_0075C420& operator=(const T80_0075C420&); };
struct T8 { int a, b; };
struct VecA_0075C420 { T80_0075C420* b; T80_0075C420* e; T80_0075C420* c; };
struct VecB_0075C420 { T8* b; T8* e; T8* c; };
struct E20_0075C420 { char pad_u2[0xf]; char f; char pad_0xd2[0x10]; };
int __cdecl FUN_0075c0c0_0075C420();
void __cdecl FUN_007595a0_0075C420(int, int);
void __cdecl FUN_00756ca0_0075C420();
void __cdecl FUN_007571d0_0075C420(int);
extern char g_b4c740_0075C420; extern char g_b4c741_0075C420; extern Cfg650_0075C420* g_b43cd8_0075C420; extern App650_0075C420* g_b43cec_0075C420; extern U650_0075C420* g_b43cf0_0075C420;
extern int g_b0d6fc_0075C420; extern int g_b4c708_0075C420; extern int g_b4c70c_0075C420;
extern int g_b4c744_0075C420; extern unsigned g_b4c748_0075C420; extern unsigned g_b4c74c_0075C420; extern unsigned short* g_b4c6b8_0075C420;
extern VecA_0075C420* g_b4c6b0_0075C420; extern VecB_0075C420* g_b4c6ac_0075C420; extern Post650_0075C420* g_b43ccc_0075C420; extern Rend650_0075C420* g_b43dd0_0075C420;
extern unsigned g_b4c754_0075C420; extern E20_0075C420* g_b4c75c_0075C420; extern Reg650_0075C420* g_b4c704_0075C420;
__forceinline T80_0075C420* copyA_0075C420(T80_0075C420* first, T80_0075C420* last, T80_0075C420* out) {
  for (int n = last - first; n > 0; --n) { *out = *first; ++first; ++out; }
  return out;
}
__forceinline T8* copyB_0075C420(T8* first, T8* last, T8* out) {
  for (int n = last - first; n > 0; --n) { out->a = first->a; out->b = first->b; ++first; ++out; }
  return out;
}
__forceinline void setOv_0075C420(Ov650_0075C420*& slot, Ov650_0075C420* v) {
  Ov650_0075C420* old = slot;
  if (v != old) {
    if (v) v->AddRef();
    slot = v;
    if (old) old->Release();
  }
}
struct View650_0075C420 {
  char Init(Terr650_0075C420* arg);
  void f7569f0_0075C420(int*); void f756b00_0075C420(int*); void f755ed0_0075C420(int, unsigned); void f755fb0_0075C420();
};
#define F_0075C420(T,o) (*(T*)((char*)this + (o)))
#define NEWOV_0075C420(o) { void* m = operator new(0xfc); Ov650_0075C420* q = m ? ((Ov650_0075C420*)m)->ctor() : 0; setOv_0075C420(F_0075C420(Ov650_0075C420*, o), q); }
#define BASE4_0075C420(o) (F_0075C420(char*, o) ? F_0075C420(char*, o) + 4 : 0)
__forceinline void callR_0075C420(Terr650_0075C420* const& h) { FUN_007595a0_0075C420(h->v1c(), h->v20()); }
#pragma code_seg(".text$0075C420")
char View650_0075C420::Init(Terr650_0075C420* arg)
{
    if (!g_b4c740_0075C420)
    {
        FUN_0075c0c0_0075C420();
    }
    if (F_0075C420(char, 0x18))
    {
        return 0;
    }
    F_0075C420(char, 0x18) = 1;
    if (!F_0075C420(char, 0x19))
    {
        g_b4c741_0075C420 = g_b43cd8_0075C420->b != 0;
    }
    if (!F_0075C420(U650_0075C420*, 0x1c))
    {
        F_0075C420(App650_0075C420*, 0x1c) = g_b43cec_0075C420;
        if (F_0075C420(App650_0075C420*, 0x1c))
        {
            F_0075C420(App650_0075C420*, 0x1c)->AddRef();
        }
    }
    if (!F_0075C420(U650_0075C420*, 0x20))
    {
        F_0075C420(U650_0075C420*, 0x20) = arg;
        arg->AddRef();
    }
    if (!F_0075C420(U650_0075C420*, 0x24))
    {
        F_0075C420(U650_0075C420*, 0x24) = g_b43cf0_0075C420;
        F_0075C420(U650_0075C420*, 0x24)->AddRef();
    }
    callR_0075C420(F_0075C420(Terr650_0075C420*, 0x20));
    int w = F_0075C420(Terr650_0075C420*, 0x20)->va8();
    if (g_b0d6fc_0075C420 != w)
    {
        FUN_00756ca0_0075C420();
        g_b0d6fc_0075C420 = w;
        FUN_007571d0_0075C420(g_b4c70c_0075C420);
    }
    App650_0075C420* app = g_b43cec_0075C420;
    g_b4c708_0075C420 = 4;
    g_b4c70c_0075C420 = 5;
    if (!F_0075C420(U650_0075C420*, 0x28))
    {
        U650_0075C420* x = app->v90();
        F_0075C420(U650_0075C420*, 0x28) = x;
        if (x)
        {
            x->AddRef();
        }
    }
    if (!F_0075C420(U650_0075C420*, 0x2c))
    {
        U650_0075C420* x = app->v84();
        F_0075C420(U650_0075C420*, 0x2c) = x;
        if (x)
        {
            x->AddRef();
        }
    }
    if (!F_0075C420(Sel650_0075C420*, 0x6c))
    {
        void* m = operator new(0xc8);
        Sel650_0075C420* q = m ? ((Sel650_0075C420*)m)->ctor() : 0;
        F_0075C420(Sel650_0075C420*, 0x6c) = q;
        q->AddRef();
        F_0075C420(Sel650_0075C420*, 0x6c)->init(arg);
    }
    if (F_0075C420(Rip650_0075C420*, 0x70) == 0)
    {
        void* m = operator new(0xb8);
        Rip650_0075C420* q = m ? ((Rip650_0075C420*)m)->ctor() : 0;
        F_0075C420(Rip650_0075C420*, 0x70) = q;
        q->AddRef();
        F_0075C420(Rip650_0075C420*, 0x70)->init();
    }
    NEWOV_0075C420(0x78)
  NEWOV_0075C420(0x7c)
  NEWOV_0075C420(0x80)
  NEWOV_0075C420(0x84)
  F_0075C420(Ov650_0075C420*, 0x78)->init(this, 0, 0);
    F_0075C420(Ov650_0075C420*, 0x7c)->init(this, 0, 1);
    F_0075C420(Ov650_0075C420*, 0x80)->init(this, 1, 0);
    F_0075C420(Ov650_0075C420*, 0x84)->init(this, 1, 1);
    int rect[4];
    rect[0] = 0;
    rect[1] = 0;
    rect[2] = g_b4c744_0075C420;
    rect[3] = g_b4c748_0075C420;
    f7569f0_0075C420(rect);
    f756b00_0075C420(rect);
    ((Sec650_0075C420*)((char*)this + 0xc))->v34(rect);
    f755ed0_0075C420(0, g_b4c748_0075C420 - 1);
    f755fb0_0075C420();
    {
        unsigned short* p = g_b4c6b8_0075C420;
        unsigned short* e = p + g_b4c74c_0075C420 * g_b4c748_0075C420;
        for (; p != e; ++p)
        {
            *p = 0;
        }
    }
    for (unsigned i = 0; i < g_b4c748_0075C420; ++i)
    {
        VecA_0075C420* a = &g_b4c6b0_0075C420[i];
        a->e = copyA_0075C420(a->e, a->e, a->b);
        VecB_0075C420* b = &g_b4c6ac_0075C420[i];
        b->e = copyB_0075C420(b->e, b->e, b->b);
    }
    {
        Post650_0075C420* post = g_b43ccc_0075C420;
        if (post)
        {
            void* me = (char*)this + 0x10;
            post->v14(me, kSC4MessageToggleTerrainGridDisplay);
            post->v14(me, kSC4MessageTerrainHeightsChanged);
            post->v14(me, kSC4MessageWaterHeightsChanged);
            post->v14(me, kSC4MessageViewZRChange2);
            post->v14(me, kSC4MessageViewTChange2);
            post->v14(me, 0xc9da96ea);
        }
    }
    {
        Rend650_0075C420* r = g_b43dd0_0075C420;
        if (r)
        {
            r->v80(this, 0, 0);
            r->v80(BASE4_0075C420(0x78), 2, 0);
            r->v80(this, 2, 0x3e8);
            r->v80(BASE4_0075C420(0x7c), 2, 0x44c);
            r->v80(F_0075C420(void*, 0x6c), 5, 0x3e8);
            r->v80(BASE4_0075C420(0x80), 5, 0x3e8);
            if (F_0075C420(void*, 0x70))
            {
                r->v80(F_0075C420(void*, 0x70), 5, 0x44c);
            }
            if (F_0075C420(void*, 0x74))
            {
                r->v80(F_0075C420(void*, 0x74), 5, 0x44c);
            }
            r->v80(BASE4_0075C420(0x84), 5, 0x44c);
        }
    }
    for (unsigned j = 0; j < g_b4c754_0075C420; ++j)
    {
        g_b4c75c_0075C420[j].f = 0;
    }
    Tex650_0075C420** slot = &F_0075C420(Tex650_0075C420*, 0x88);
    Tex650_0075C420* tx = *slot;
    if (tx)
    {
        *slot = 0;
        tx->f8090e0();
    }
    g_b4c704_0075C420->v14(0xa990b2f0, slot);
    return 1;
}
#pragma code_seg()
