#include "SC4MessageIDs.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Reg879 { V64 V4 V1 virtual void Register(void*, int); };
struct RC879 { virtual void vfn_0x00(); virtual void AddRef(); };
struct Res879 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void f6(unsigned, const char*, int); };
struct MS879 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void f5(void*, unsigned); };
struct TM879 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void f18(int*); };
struct Flt879 { void* vt; void* vt2; int x8; int xc; int x10; void Ctor(); };
extern unsigned char g879_once;
extern Reg879* g879_reg;
extern Res879* g879_res;
extern MS879* g879_ms;
extern RC879* g879_a;
extern RC879* g879_b;
extern RC879* g879_c;
extern TM879* g879_tm;
extern void* g879_vt1[];
extern void* g879_vt2[];
void __cdecl FUN_004a2a30();
struct PM879 {
    void* vt; char x4[8]; char inited; char unknown_0x0d[4];
    RC879* x14; RC879* x18; RC879* x1c; RC879* x20; int x24;
    void LoadAll();
    bool Init();
};
#pragma code_seg(".text$004A4380")
bool PM879::Init()
{
    if (!inited)
    {
        inited = 1;
        if (!g879_once)
        {
            g879_once = 1;
            g879_reg->Register((void*)FUN_004a2a30, 0);
            LoadAll();
        }
        g879_res->f6(0xbeaf1a2, "TextDecal", 0);
        MS879* ms = g879_ms;
        if (ms)
        {
            void* p = x4;
            ms->f5(p, kSC4MessageViewZRChange3);
            ms->f5(p, kSC4MessagePostViewFilterChange);
            ms->f5(p, kSC4MessagePostCityInit);
            ms->f5(p, 0xbeaf1a2);
        }
        if (!x14)
        {
            x14 = g879_a;
            x14->AddRef();
        }
        if (!x18)
        {
            x18 = g879_b;
            x18->AddRef();
        }
        if (!x1c)
        {
            Flt879* f = (Flt879*)operator new(0x14);
            RC879* r;
            if (f)
            {
                f->Ctor();
                f->vt = g879_vt1;
                f->vt2 = g879_vt2;
                f->xc = 0;
                f->x10 = 0;
                r = (RC879*)f;
            }
            else
            {
                r = 0;
            }
            x1c = r;
            x1c->AddRef();
        }
        if (!x20)
        {
            x20 = g879_c;
            x20->AddRef();
        }
        if (!x24)
        {
            int v = 0;
            g879_tm->f18(&v);
            if (v)
            {
                x24 = v;
            }
        }
    }
    return true;
}
#pragma code_seg()




