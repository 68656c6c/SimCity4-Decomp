#include "cRZTimer.h"
struct O1_810 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void F5(); };
struct O2_810 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual bool F7(); virtual void vfn_0x20(); virtual void F9(); };
struct HE_810 { int a, b, c; };
struct Cmp_810 { char c; };
void __cdecl Adj_810(HE_810*, int, int, HE_810, Cmp_810);
struct X_810 {
    char pad_u1[0xe0]; cRZTimer tm; char pad_0xe1[0x3f - 0x17]; O1_810* m120; char pad_0x124[0x4c]; int m170; char pad_0x174[0xc];
    HE_810* m180; HE_810* m184; char pad_0x188[4]; Cmp_810 m18c; char pad_0x18d[3]; O2_810* m190;
    void F();
};
#pragma code_seg(".text$008102D0")
void X_810::F()
{
    if (m120) m120->F5();
    if (m120) {
        O1_810* p = m120;
        m120 = 0;
        p->Release();
    }
    tm.Reset();
    m170 = 0;
    if (m190 && m190->F7()) m190->F9();
    while (m180 != m184) {
        Cmp_810 c = m18c;
        HE_810* last = m184;
        HE_810* first = m180;
        HE_810 v = last[-1];
        last[-1] = *first;
        Adj_810(first, 0, (last - 1) - first, v, c);
        m184--;
    }
}
#pragma code_seg()



