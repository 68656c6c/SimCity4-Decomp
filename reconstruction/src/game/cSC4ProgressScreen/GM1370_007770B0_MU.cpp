#include "SC4MessageIDs.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
typedef unsigned int uint;
struct Msg_007770B0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual uint GetType(); };
struct RefObj_007770B0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
struct AutoRef_007770B0 { RefObj_007770B0* p; void FUN_005447b0(int); };
struct RZStr_007770B0 { void* vt; char* b; char* e; char* c; int x; };
struct SLBuf_007770B0 { int a; int b; int c; char unknown_0x0c[0x24]; void FUN_00602b70(uint, uint, uint, int, int); void FUN_00602be0(); };
struct Ent_007770B0 { uint a; uint b; };
struct Obj18_007770B0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual int s18(); };
struct Svc94_007770B0 { V16 V16 V1 V1 V1 virtual Obj18_007770B0* s35(); };
struct SvcEC_007770B0 { V4 V4 V1 V1 virtual void s10(RZStr_007770B0*); V64 V4 V4 V4 virtual int s87(); };
extern SvcEC_007770B0* DAT_00b43cec_007770B0;
extern Svc94_007770B0* DAT_00b43c94_007770B0;
extern Ent_007770B0 DAT_00ab52a4[][3];
extern void* PTR_FUN_00a80810_007770B0;
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct Prog_007770B0 { char unknown_0x00[0x10]; AutoRef_007770B0 r10; AutoRef_007770B0 r14; char DoMessage(Msg_007770B0* m); };
char __cdecl FUN_005dda40_007770B0(RZStr_007770B0*, AutoRef_007770B0*, AutoRef_007770B0*, int, int);
#pragma code_seg(".text$007770B0")
char Prog_007770B0::DoMessage(Msg_007770B0* m)
{
    if (m->GetType() != kSC4MessagePreCityInit)
    {
        return 0;
    }
    RZStr_007770B0 s;
    s.b = 0;
    s.e = 0;
    s.c = 0;
    char* p = (char*)RZSTLAlloc(8);
    s.b = p;
    s.e = p;
    s.c = p + 8;
    *p = 0;
    s.vt = &PTR_FUN_00a80810_007770B0;
    s.x = 0;
    DAT_00b43cec_007770B0->s10(&s);
    RefObj_007770B0* o = r14.p;
    if (o)
    {
        r14.p = 0;
        o->Release();
    }
    o = r10.p;
    if (o)
    {
        r10.p = 0;
        o->Release();
    }
    if (!FUN_005dda40_007770B0(&s, &r10, &r14, 0, 0))
    {
        int i = DAT_00b43c94_007770B0->s35()->s18();
        int j = DAT_00b43cec_007770B0->s87();
        SLBuf_007770B0 b1;
        b1.FUN_00602b70(0x856ddbac, 0x6a1eed2c, DAT_00ab52a4[i][j].a, 9, 0);
        SLBuf_007770B0 b2;
        b2.FUN_00602b70(0x856ddbac, 0x6a1eed2c, DAT_00ab52a4[i][j].b, 9, 0);
        if (b1.b)
        {
            r10.FUN_005447b0(b1.b);
        }
        if (b2.b)
        {
            r14.FUN_005447b0(b2.b);
        }
        b2.FUN_00602be0();
        b1.FUN_00602be0();
    }
    s.vt = &PTR_FUN_00a80810_007770B0;
    if (s.b)
    {
        RZSTLFree(s.b);
    }
    return 1;
}
#pragma code_seg()















