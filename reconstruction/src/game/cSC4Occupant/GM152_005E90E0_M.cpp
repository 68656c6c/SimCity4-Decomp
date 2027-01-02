#include "SC4MessageIDs.h"
struct G152_O_005E90E0 {
    virtual void a0();
    virtual void AddRef();
    virtual void Release();
    virtual void a3();
    virtual void a4();
    virtual void M14(unsigned v);
    virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11();
    virtual void M30(void *o);
    virtual void a13(); virtual void a14(); virtual void a15();
    virtual void M40(int v);
    virtual void b1(); virtual void b2(); virtual void b3(); virtual void b4();
    virtual void M54(unsigned v);
    virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual void e1(); virtual void e2(); virtual void e3();
    virtual void M84(void *o);
};
struct G152_L_005E90E0 { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void M10(G152_O_005E90E0 *o, int x); };
struct G152_M_005E90E0 { G152_O_005E90E0 *Ctor_009134D6(); };
void *__cdecl G152_New_009133DA(unsigned n);
extern G152_L_005E90E0 *DAT_00b43ccc;
extern G152_L_005E90E0 *DAT_00b23194;
struct G152_B_005E90E0 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4();
    virtual bool M14();
    virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11();
    virtual void a12(); virtual void a13(); virtual void a14(); virtual void M3C(unsigned id, int x);
    virtual int M40();
    char pad_0x4[0x2e - 4]; unsigned char f2e;
    void SetHighlight(int v, char quiet);
};
#pragma code_seg(".text$005E90E0")
void G152_B_005E90E0::SetHighlight(int v, char quiet)
{
    int old = M40();
    if (old != v) {
        f2e = (f2e & 0xf) + (char)v * 16;
        if (M14()) {
            if (DAT_00b23194 == 0)
                DAT_00b23194 = DAT_00b43ccc;
            if (quiet) {
                M3C(kSC4MessageChangeOccupant, 0);
                return;
            }
            void *m = G152_New_009133DA(0x2c);
            G152_O_005E90E0 *o = m ? ((G152_M_005E90E0 *)m)->Ctor_009134D6() : 0;
            o->AddRef();
            o->M14(kSC4MessageOccupantHighlightChange);
            o->M30(this);
            o->M84(this);
            o->M40(old);
            o->M54(v);
            DAT_00b23194->M10(o, 0);
            o->Release();
        }
    }
}
#pragma code_seg()
