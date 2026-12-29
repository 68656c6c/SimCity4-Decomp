//@@block 0043DFD0
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Msg43_0043DFD0 { V4 virtual unsigned ty(); V4 V4 V1 virtual unsigned s14(); V16 V1 virtual void *s32(); };
struct Sb43_0043DFD0 { V4 virtual void s4_0043DFD0(); };
struct G43_0043DFD0 { V16 V1 V1 virtual char s18(); };
struct Tm43_0043DFD0 { char c; unsigned el(); void rs(); };
extern G43_0043DFD0 *DAT_00b43d5c_0043DFD0;
struct A043_0043DFD0 { virtual void a0_0043DFD0(); char pad_0xad[0xc]; void upd_0043DFD0(); void bal_0043DFD0(int); };
struct S43b_0043DFD0 {
    virtual bool F(Msg43_0043DFD0 *m);
    char pad_0x4[0xb0 - 4]; int fb0; char pad_0xb4[0x270 - 0xb4]; Tm43_0043DFD0 t; char pad_0x271[0x2a8 - 0x271];
};
struct S43_0043DFD0 : A043_0043DFD0, S43b_0043DFD0, Sb43_0043DFD0 {
    bool F(Msg43_0043DFD0 *m);
};
#pragma code_seg(".text$0043DFD0")
bool S43_0043DFD0::F(Msg43_0043DFD0 *m)
{
    switch (m->ty())
    {
    case 0x86ad10ee:
        if (fb0 && DAT_00b43d5c_0043DFD0 && DAT_00b43d5c_0043DFD0->s18() && t.el() > 2)
        {
            upd_0043DFD0();
            bal_0043DFD0(1);
            t.rs();
        }
        break;
    case 0x4bc42c48:
        if (m->s32() == (Sb43_0043DFD0 *)this)
        {
            upd_0043DFD0();
            bal_0043DFD0(1);
        }
        break;
    case 0x9d92fc3:
    {
        unsigned k = m->s14();
        if (k >= 2 && (k <= 3 || k == 5))
            s4_0043DFD0();
        break;
    }
    }
    return S43b_0043DFD0::F(m);
}
#pragma code_seg()
