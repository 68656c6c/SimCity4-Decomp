#include "SC4MessageIDs.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Obj650_007ED720 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); };
struct Snd650_007ED720 : Obj650_007ED720 {
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void v1c(int, unsigned, int); };
struct Msg650_007ED720 {
  virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10();
  virtual void v14(unsigned);
      virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
      virtual void vfn_0x28();
      virtual void v2c(int);
  Msg650_007ED720* ctor();
};
struct Poster_007ED720 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void v10(Msg650_007ED720*, int); };
struct Ctx650_007ED720 { char pad_u1[0xc]; int mc; };
struct Zoom650_007ED720 {
  V16 V16 V4 V4 V4 V1 V1 V1 virtual float vbc(); virtual void vc0(int, unsigned);
  V4 V4 V1 virtual char ve8(int, void*);
  V16 V4 V4 V4 V1 V1 virtual void v164(int, int, int);
};
int __cdecl FUN_004ecd60_007ED720();
int __stdcall FUN_004f7bb0_007ED720(int, int);
void* __cdecl FUN_009133da_007ED720(unsigned);
extern Snd650_007ED720* g_b43cb8_007ED720; extern Ctx650_007ED720* g_b43dd8_007ED720; extern Poster_007ED720* g_b43ccc_007ED720; extern Zoom650_007ED720* g_b43cf4_007ED720;
extern unsigned g_abc05c_007ED720[];
struct Evt650_007ED720 { char pad_u2[8]; unsigned id; };
struct View650_007ED720 {
  V16 V16 V16 V4 V4 V1 V1 V1 virtual void vec(); virtual void vf0_007ED720();
  void f7e5910_007ED720(unsigned, bool);
  void f7ec620_007ED720(unsigned, unsigned, unsigned, unsigned, void*);
  void f7ec680_007ED720(unsigned, unsigned, unsigned, unsigned, void*);
  void f7e5c10_007ED720(unsigned, unsigned, unsigned, unsigned);
  void DoLandscapeMenu(unsigned a1, Evt650_007ED720* evt);
};
#define SOUND_007ED720(S, C, BIT) \
  if (S) { \
    S->AddRef(); \
    Obj650_007ED720* tmp; \
    if (FUN_004ecd60_007ED720() == 0) { flags = BIT; tmp = 0; } else tmp = (Obj650_007ED720*)a1; \
    if ((flags & BIT) && tmp) tmp->Release(); \
    Ctx650_007ED720* C = g_b43dd8_007ED720; \
    S->v1c(1, g_abc05c_007ED720[C->mc], FUN_004f7bb0_007ED720(0, 0)); \
  }
#define POST_007ED720(VAL) { \
    Poster_007ED720* post = g_b43ccc_007ED720; \
    if (post) { \
      void* mem = FUN_009133da_007ED720(0x2c); \
      Msg650_007ED720* m = mem ? ((Msg650_007ED720*)mem)->ctor() : 0; \
      m->AddRef(); \
      m->v14(kSC4MessageTerrainDoErosion); \
      m->v2c(VAL); \
      post->v10(m, 0); \
      m->Release(); \
    } \
  }
#define ZOOM_007ED720(VAL) { \
    Zoom650_007ED720* z = g_b43cf4_007ED720; \
    if (z) { \
      *(float*)&a1 = z->vbc(); \
      z->vc0(VAL, a1); \
    } \
  }
#pragma code_seg(".text$007ED720")
void View650_007ED720::DoLandscapeMenu(unsigned a1, Evt650_007ED720* evt)
{
    int flags = 0;
    volatile int vv = flags;
    {
        unsigned id = evt->id;
        switch (id)
        {
            case 0xa32ddd2:
            case 0x899231e6:
            {
                vf0_007ED720();
                Zoom650_007ED720* z = g_b43cf4_007ED720;
                if (z && z->ve8(6, &a1))
                {
                    f7e5910_007ED720(a1, id == 0x899231e6);
                }
                break;
            }
            case 0xaa44502:
            {
                Snd650_007ED720* s = g_b43cb8_007ED720;
                SOUND_007ED720(s, c, 1)
    POST_007ED720(0)
    if (s) s->Release();
                break;
            }
            case 0xaa44503:
            {
                Snd650_007ED720* s = g_b43cb8_007ED720;
                SOUND_007ED720(s, c, 2)
    POST_007ED720(1)
    if (s) s->Release();
                break;
            }
            case 0xaa44504:
            {
                Snd650_007ED720* s = g_b43cb8_007ED720;
                SOUND_007ED720(s, c, 4)
    ZOOM_007ED720(1)
    if (s) s->Release();
                break;
            }
            case 0x152231f3:
            f7ec620_007ED720(a1, id, 0xea33d694, 0x4a2b2462, (char*)this + 0x2ac);
            break;
            case 0xaa44505:
            {
                Snd650_007ED720* s = g_b43cb8_007ED720;
                SOUND_007ED720(s, c, 8)
    ZOOM_007ED720(0)
    if (s) s->Release();
                break;
            }
            case 0x29923215:
            f7ec620_007ED720(a1, 0x29923215, 0x8a3143b7, 0x4a2b2462, (char*)this + 0x2bc);
            break;
            case 0x49e95d2b:
            f7e5c10_007ED720(0xe9923283, 0x49923239, a1, id);
            break;
            case 0x4a22ea06:
            f7ec680_007ED720(a1, 0x4a22ea06, 0x8a2602bb, 0xea5ad08d, (char*)this + 0x2cc);
            break;
            case 0x4a551a6b:
            {
                vec();
                Zoom650_007ED720* z = g_b43cf4_007ED720;
                if (z)
                {
                    z->v164(1, 1, 1);
                }
                break;
            }
            case 0x4a32ddc7:
            vf0_007ED720();
            f7e5910_007ED720(0xa33e37b, false);
            break;
            case 0x6a3d638c:
            f7ec620_007ED720(a1, 0x6a3d638c, 0x8a3f131b, 0x4a2b2462, (char*)this + 0x2b4);
            break;
            case 0x8991ee08:
            f7e5c10_007ED720(0x9923283, 0x49923239, a1, id);
            break;
            case 0xc99231da:
            f7ec620_007ED720(a1, id, 0x6a33d682, 0x4a2b2462, (char*)this + 0x2a4);
            break;
            case 0x36:
            case 0x8a32dddb:
            f7e5c10_007ED720(0xaaa44448, 0xca35cbed, a1, id);
            break;
            case 0xea32ddbb:
            vf0_007ED720();
            f7e5910_007ED720(0xea33e2fd, false);
            break;
            case 0xea32dde5:
            vf0_007ED720();
            f7e5910_007ED720(0x4a524342, false);
            break;
        }
    }
}
#pragma code_seg()



