#include "SC4MessageIDs.h"
#define FLD(T,p,o) (*(T*)((char*)(p)+(o)))
#define GV(T,a) (*(T*)(a))
struct IQ0 { virtual char s0(unsigned, void **); };
struct IU { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void s2(); };
struct IM { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned s4();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual int s9(); virtual int *s10();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual int s14(); virtual int *s15();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual int s19();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual int s24();
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual IQ0 *s32(); };
struct R4 { int a, b, c, d; };
struct AC {
    char DoMessage(IM *m);
    void FUN_004465d0(IU *);
    void FUN_00446760();
    void FUN_00445f10(R4 *, void *);
    void FUN_00446510(void *);
    void FUN_00446d20();
    void FUN_00445e80(int, void *);
    void FUN_004465a0();
};
#pragma code_seg(".text$00446EB0")
char AC::DoMessage(IM *m) {
    unsigned t = m->s4();
    switch (t) {
    case kSC4MessageBudgetForOccupantChanged: {
        IQ0 *o = m->s32();
        IU *p = 0;
        if (o->s0(0x26bb767e, (void **)&p)) FUN_004465d0(p);
        if (p) p->s2();
        break;
    }
    case 0x231bbf91:
        FUN_00446760();
        break;
    case 0x8a07ae00: {
        int a = m->s24();
        int b = m->s19();
        int c = m->s14();
        int d = m->s9();
        R4 r;
        r.a = d;
        r.b = c;
        r.c = b;
        r.d = a;
        if (FLD(int, this, 0x50)) {
            int out[4];
            FUN_00445f10(&r, out);
            FUN_00446510(out);
        }
        break;
    }
    case kSC4MessageViewTChange3:
        FUN_00446d20();
        break;
    case kSC4MessageViewZRChange3: {
        int *p = m->s10();
        int *q = m->s15();
        FLD(int, this, 0x28) = *q;
        if (FLD(int, this, 0x50)) {
            int lim = FLD(int, this, 0x2c);
            bool dl = p[0] >= lim;
            bool cl = q[0] >= lim;
            if ((p[1] != q[1] && dl && cl) || cl != dl) {
                FUN_00445e80(GV(int, 0xb43dd8) + 0x3ec, (char *)this + 0x30);
                FUN_004465a0();
            }
        }
        break;
    }
    }
    return 1;
}
#pragma code_seg()



