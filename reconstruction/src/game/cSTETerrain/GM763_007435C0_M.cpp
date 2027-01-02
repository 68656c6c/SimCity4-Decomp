#include "SC4MessageIDs.h"
struct Ref { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void f2(); };
struct Atm {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void f6(void*, int); };
struct Inp : Ref {
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c();
    virtual void f20(void*); };
struct Msg {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void f6(void*, unsigned); };
struct Cmd {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void f9(unsigned); };
struct CmdPtr { Cmd* p; void FUN_00562dd0(); };
struct Svc {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void f5(unsigned, unsigned, CmdPtr*); };
struct View3D : Ref { void FUN_007560f0(); };
Atm* __cdecl FUN_00602600();
Svc* __cdecl FUN_008793ec();
extern Msg* DAT_00b43ccc;
#pragma code_seg(".text$007435C0")
struct cSTETerrain_007435C0 { char pad_0x0[0xc]; char f_0xc; char pad_0xd[0xf]; Ref* f_0x1c; Inp* f_0x20; Ref* f_0x24; char pad_0x28[0x44]; void* f_0x6c; char pad_0x70[0x70]; void* f_0xe0; char pad_0xe4[0x4]; View3D* f_0xe8; char f_0xec; char pad_0xed[0x3]; Ref* f_0xf0; Ref* f_0xf4; Ref* f_0xf8; Ref* f_0xfc; Ref* f_0x100; Ref* f_0x104;  char Shutdown(); };
char cSTETerrain_007435C0::Shutdown()
{
    if (f_0xc) {
        f_0xc = 0;
        Atm* atm = FUN_00602600();
        if (atm) atm->f6((char*)this + 4, 0xc0);
        if (f_0x20) {
            f_0x20->f20((char*)this + 4);
            f_0x20->f2();
            f_0x20 = 0;
        }
        Msg* m = DAT_00b43ccc;
        if (m) {
            void* l = (char*)this + 4;
            m->f6(l, kSC4MessagePostCityInit);
            m->f6(l, kSC4MessageViewZRChange3);
            m->f6(l, kSC4MessageTerrainDoErosion);
            m->f6(l, kSC4MessageWeatherCycleCompleted);
            m->f6(l, 0xc4a6af0);
            m->f6(l, 0xc4a6af1);
            m->f6(l, 0xc4a6af2);
            m->f6(l, 0xc4a6af3);
            m->f6(l, 0xc4a6af4);
            m->f6(l, 0xc4a6af5);
            m->f6(l, 0xc4a6af6);
        }
        CmdPtr c;
        c.p = 0;
        Svc* s = FUN_008793ec();
        if (s) s->f5(0xeb903a32, 0xcb90253a, &c);
        if (c.p) {
            c.p->f9(0xc4a6af0);
            c.p->f9(0xc4a6af1);
            c.p->f9(0xc4a6af2);
            c.p->f9(0xc4a6af3);
            c.p->f9(0xc4a6af4);
            c.p->f9(0xc4a6af5);
            c.p->f9(0xc4a6af6);
        }
        if (f_0xfc) { f_0xfc->f2(); f_0xfc = 0; }
        if (f_0x104) { f_0x104->f2(); f_0x104 = 0; }
        if (f_0x100) { f_0x100->f2(); f_0x100 = 0; }
        if (f_0xf8) { f_0xf8->f2(); f_0xf8 = 0; }
        if (f_0xf4) { f_0xf4->f2(); f_0xf4 = 0; }
        if (f_0xf0) { f_0xf0->f2(); f_0xf0 = 0; }
        if (f_0xe8) {
            f_0xe8->FUN_007560f0();
            f_0xe8->f2();
            f_0xe8 = 0;
            f_0xec = 0;
        }
        if (f_0x24) { f_0x24->f2(); f_0x24 = 0; }
        if (f_0x1c) { f_0x1c->f2(); f_0x1c = 0; }
        if (f_0xe0) { operator delete(f_0xe0); f_0xe0 = 0; }
        if (f_0x6c) { operator delete(f_0x6c); f_0x6c = 0; }
        c.FUN_00562dd0();
    }
    return 1;
}
#pragma code_seg()
