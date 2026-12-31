#include "gzcom.h"
struct cRZString_7780_00707780 { char d[0x14]; cRZString_7780_00707780(const char *s); ~cRZString_7780_00707780(); };
struct cIGZMessageServer_7780_00707780 {
    virtual void aA0(); virtual void aA1(); virtual void aA2(); virtual void aA3();
    virtual void aB0(); virtual void aB1(); virtual void aB2(); virtual void aB3();
    virtual void aC0(); virtual void aC1(); virtual void aC2(); virtual void aC3();
    virtual void aD0(); virtual void aD1(); virtual void aD2(); virtual void aD3();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual bool AddNotification(void *target, int msg, cRZString_7780_00707780 &name, int pri); };
extern cIGZUnknown *g_b43cec, *g_b43d68, *g_b43d88, *g_b43d20, *g_b43d18, *g_b43d08, *g_b43d94, *g_b43da0, *g_b43da8, *g_b43d14, *g_b43ccc_00707780;
extern cIGZMessageServer_7780_00707780 *g_b43d5c_00707780;
extern bool g_b4afc8_00707780;
#define GET_00707780(m, g) if (!m) { m = g; if (!m) return false; m->AddRef(); }
struct cSC4TractDeveloper_7780_00707780 {
    virtual void v0_00707780();
    int target;
    int p8;
    bool initialized;
    char pad_u1[3];
    cIGZUnknown *m10;
    cIGZUnknown *m14, *m18, *m1c, *m20, *m24, *m28, *m2c, *m30, *m34, *m38, *m3c;
    void Setup_00707780();
    bool Init();
};
#pragma code_seg(".text$00707780")
bool cSC4TractDeveloper_7780_00707780::Init()
{
    if (!initialized)
    {
        if (!g_b4afc8_00707780) g_b4afc8_00707780 = true;
        Setup_00707780();
        GET_00707780(m18, g_b43cec)
        GET_00707780(m1c, g_b43d68)
        GET_00707780(m20, g_b43d88)
        GET_00707780(m28, g_b43d20)
        GET_00707780(m24, g_b43d18)
        GET_00707780(m2c, g_b43d08)
        GET_00707780(m30, g_b43d94)
        GET_00707780(m34, g_b43da0)
        GET_00707780(m38, g_b43da8)
        GET_00707780(m3c, g_b43d14)
        cIGZMessageServer_7780_00707780 *ms = g_b43d5c_00707780;
        if (!ms) return false;
        cRZString_7780_00707780 name("cSC4TractDeveloper");
        ms->AddNotification(&target, 6, name, 2);
        ms->AddNotification(&target, 7, name, 2);
        GET_00707780(m14, g_b43ccc_00707780)
        initialized = true;
    }
    return true;
}
#pragma code_seg()
