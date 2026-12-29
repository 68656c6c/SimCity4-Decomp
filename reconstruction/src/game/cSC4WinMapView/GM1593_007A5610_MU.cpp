//@@block 007A5610
#include <list>
struct G201V_007A5610_007A5610 { virtual void d0_007A5610(); virtual void d1_007A5610(); virtual void d2_007A5610(); virtual void d3_007A5610(); virtual void d4_007A5610(); virtual void d5_007A5610(); virtual void d6_007A5610(); virtual void d7_007A5610(); virtual void d8_007A5610(); virtual void d9_007A5610(); virtual void d10_007A5610(); virtual void d11_007A5610(); virtual void d12_007A5610(); virtual void d13_007A5610(); virtual void d14_007A5610(); virtual void d15(); virtual void d16(); virtual void d17_007A5610(); virtual void d18_007A5610(); virtual void d19_007A5610(); virtual void d20_007A5610(); virtual void d21_007A5610(); virtual void d22_007A5610(); virtual void M5C(); virtual void d24_007A5610(); virtual void d25_007A5610(); virtual void d26_007A5610(); virtual void d27_007A5610(); virtual void d28_007A5610(); virtual void d29_007A5610(); virtual void d30_007A5610(); virtual void d31_007A5610(); virtual void d32_007A5610(); virtual void d33_007A5610(); virtual void d34_007A5610(); virtual void d35_007A5610(); virtual void d36_007A5610(); virtual void d37_007A5610(); virtual void d38_007A5610(); virtual void d39_007A5610(); virtual void d40_007A5610(); virtual void d41_007A5610(); virtual void d42_007A5610(); virtual void d43_007A5610(); virtual void d44_007A5610(); virtual void d45_007A5610(); virtual void d46_007A5610(); virtual void d47_007A5610(); virtual void d48_007A5610(); virtual void d49_007A5610(); virtual void d50_007A5610(); virtual void d51_007A5610(); virtual void d52_007A5610(); virtual void d53_007A5610(); virtual void d54_007A5610(); virtual void d55_007A5610(); virtual void d56_007A5610(); virtual void d57_007A5610(); virtual void d58_007A5610(); virtual void d59_007A5610(); virtual void d60_007A5610(); virtual void d61_007A5610(); virtual void d62_007A5610(); virtual void d63_007A5610(); virtual void d64_007A5610(); virtual void d65_007A5610(); virtual void d66_007A5610(); virtual void d67_007A5610(); virtual void M110(int a, bool b); };
struct G201O_007A5610_007A5610 { virtual void d0_007A5610(); virtual void d1_007A5610(); virtual void d2_007A5610(); virtual void d3_007A5610(); virtual void d4_007A5610(); virtual void d5_007A5610(); virtual void d6_007A5610(); virtual void d7_007A5610(); virtual void d8_007A5610(); virtual void d9_007A5610(); virtual void d10_007A5610(); virtual void d11_007A5610(); virtual void d12_007A5610(); virtual void d13_007A5610(); virtual void d14_007A5610(); virtual void d15(); virtual void d16(); virtual void d17_007A5610(); virtual void d18_007A5610(); virtual void d19_007A5610(); virtual void d20_007A5610(); virtual void d21_007A5610(); virtual void d22_007A5610(); virtual void d23_007A5610(); virtual void d24_007A5610(); virtual void d25_007A5610(); virtual void d26_007A5610(); virtual void d27_007A5610(); virtual void d28_007A5610(); virtual void d29_007A5610(); virtual void d30_007A5610(); virtual void d31_007A5610(); virtual void d32_007A5610(); virtual void d33_007A5610(); virtual void d34_007A5610(); virtual struct G201V_007A5610_007A5610 *M8C(unsigned id); };
bool __cdecl G201Chk_009AFD4F_007A5610(G201O_007A5610_007A5610 *o, unsigned id);
struct cSC4WinMapView_007A5610 {
    char pad_u1[0x50]; G201O_007A5610_007A5610 *o50;
    char pad_0x54[0x9c8 - 0x54]; std::list<void*> lst;
    char pad_0x9cc[0x9d4 - 0x9cc]; void *opt; char hasOpt;
    void Base_007A49B0_007A5610(void *t);
    void Base_007A04F0_007A5610(void *t);
    void ResetDataView();
};
#pragma code_seg(".text$007A5610")
void cSC4WinMapView_007A5610::ResetDataView()
{
    bool on = true;
    void *t;
    if (!lst.empty())
    {
        t = lst.front();
    }
    else
    {
        if (hasOpt)
        {
            t = opt;
            on = false;
        }
        else
        {
            t = 0;
        }
    }
    Base_007A49B0_007A5610(t);
    G201V_007A5610_007A5610 *a = o50->M8C(0x8a2871d6);
    G201V_007A5610_007A5610 *b = o50->M8C(0x8a2871c5);
    if (!(!a))
    {
        a->M110(1, !on);
    }
    if (b)
    {
        b->M110(1, on);
        if (on)
        {
            b->M5C();
        }
    }
    if (G201Chk_009AFD4F_007A5610(o50, 0x8a2871c3))
    {
        Base_007A04F0_007A5610(t);
    }
}
#pragma code_seg()



