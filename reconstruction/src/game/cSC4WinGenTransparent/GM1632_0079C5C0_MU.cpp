//@@block 0079C5C0
struct G197Ch_0079C5C0_0079C5C0 { virtual void d0_0079C5C0(); virtual void d1_0079C5C0(); virtual void d2_0079C5C0(); virtual void d3_0079C5C0(); virtual void d4_0079C5C0(); virtual void d5_0079C5C0(); virtual void d6_0079C5C0(); virtual void d7_0079C5C0(); virtual void d8_0079C5C0(); virtual void d9_0079C5C0(); virtual void d10_0079C5C0(); virtual void d11_0079C5C0(); virtual void d12_0079C5C0(); virtual void d13_0079C5C0(); virtual void d14_0079C5C0(); virtual void d15(); virtual void d16(); virtual void d17_0079C5C0(); virtual void d18_0079C5C0(); virtual void d19_0079C5C0(); virtual void d20_0079C5C0(); virtual void d21_0079C5C0(); virtual void d22_0079C5C0(); virtual void d23_0079C5C0(); virtual void d24_0079C5C0(); virtual void d25_0079C5C0(); virtual void d26_0079C5C0(); virtual void d27_0079C5C0(); virtual void d28_0079C5C0(); virtual void d29_0079C5C0(); virtual void d30_0079C5C0(); virtual void d31_0079C5C0(); virtual void d32_0079C5C0(); virtual void d33_0079C5C0(); virtual void d34_0079C5C0(); virtual void d35_0079C5C0(); virtual void d36_0079C5C0(); virtual void d37_0079C5C0(); virtual void d38_0079C5C0(); virtual void d39_0079C5C0(); virtual void d40_0079C5C0(); virtual void d41_0079C5C0(); virtual void d42_0079C5C0(); virtual void d43_0079C5C0(); virtual void d44_0079C5C0(); virtual void d45_0079C5C0(); virtual void d46_0079C5C0(); virtual void d47_0079C5C0(); virtual void d48_0079C5C0(); virtual void d49_0079C5C0(); virtual void d50_0079C5C0(); virtual void d51_0079C5C0(); virtual void d52_0079C5C0(); virtual void d53_0079C5C0(); virtual void d54_0079C5C0(); virtual void d55_0079C5C0(); virtual void d56_0079C5C0(); virtual void d57_0079C5C0(); virtual void d58_0079C5C0(); virtual void d59_0079C5C0(); virtual void d60_0079C5C0(); virtual void d61_0079C5C0(); virtual bool M0F8(int x, int y); virtual void d63_0079C5C0(); virtual void d64_0079C5C0(); virtual void d65_0079C5C0(); virtual void d66_0079C5C0(); virtual bool M10C(unsigned f); virtual void d68_0079C5C0(); virtual void d69_0079C5C0(); virtual void d70_0079C5C0(); virtual bool M11C(); };
struct G197L_0079C5C0_0079C5C0;
struct G197N_0079C5C0_0079C5C0 { G197N_0079C5C0_0079C5C0 *next; G197N_0079C5C0_0079C5C0 *prev; G197Ch_0079C5C0_0079C5C0 *item; };
struct G197L_0079C5C0_0079C5C0 { G197N_0079C5C0_0079C5C0 *head; };
struct cSC4WinGenTransparent_0079C5C0 { virtual void d0_0079C5C0(); virtual void d1_0079C5C0(); virtual void d2_0079C5C0(); virtual void d3_0079C5C0(); virtual void d4_0079C5C0(); virtual void d5_0079C5C0(); virtual void d6_0079C5C0(); virtual void d7_0079C5C0(); virtual void d8_0079C5C0(); virtual void d9_0079C5C0(); virtual void d10_0079C5C0(); virtual void d11_0079C5C0(); virtual void d12_0079C5C0(); virtual void d13_0079C5C0(); virtual void d14_0079C5C0(); virtual void d15(); virtual void d16(); virtual void d17_0079C5C0(); virtual void d18_0079C5C0(); virtual void d19_0079C5C0(); virtual void d20_0079C5C0(); virtual void d21_0079C5C0(); virtual void d22_0079C5C0(); virtual void d23_0079C5C0(); virtual void d24_0079C5C0(); virtual void d25_0079C5C0(); virtual void d26_0079C5C0(); virtual void d27_0079C5C0(); virtual void d28_0079C5C0(); virtual void d29_0079C5C0(); virtual void d30_0079C5C0(); virtual void d31_0079C5C0(); virtual void d32_0079C5C0(); virtual void d33_0079C5C0(); virtual void d34_0079C5C0(); virtual void d35_0079C5C0(); virtual void d36_0079C5C0(); virtual void d37_0079C5C0(); virtual void d38_0079C5C0(); virtual void d39_0079C5C0(); virtual void d40_0079C5C0(); virtual void d41_0079C5C0(); virtual void d42_0079C5C0(); virtual void d43_0079C5C0(); virtual void d44_0079C5C0(); virtual void d45_0079C5C0(); virtual void d46_0079C5C0(); virtual void d47_0079C5C0(); virtual void d48_0079C5C0(); virtual void d49_0079C5C0(); virtual void d50_0079C5C0(); virtual void d51_0079C5C0(); virtual void d52_0079C5C0(); virtual void d53_0079C5C0(); virtual void d54_0079C5C0(); virtual void d55_0079C5C0(); virtual void d56_0079C5C0(); virtual void d57_0079C5C0(); virtual void d58_0079C5C0(); virtual void d59_0079C5C0(); virtual void M0F0_0079C5C0(int *x, int *y); G197L_0079C5C0_0079C5C0 *Lock_0099B94A_0079C5C0(); unsigned Unlock_0099D3D2_0079C5C0(G197L_0079C5C0_0079C5C0 *l); bool IsPointInWindowWindowCoordinates(int x, int y); char pad_0xad[0xa4]; int l, t, r, b; };
#pragma code_seg(".text$0079C5C0")
bool cSC4WinGenTransparent_0079C5C0::IsPointInWindowWindowCoordinates(int x, int y)
{
    if ((x >= 0 && y >= 0 && x < r - l && y < b - t) == 0)
    {
        return false;
    }
    M0F0_0079C5C0(&x, &y);
    G197L_0079C5C0_0079C5C0 *list = Lock_0099B94A_0079C5C0();
    bool res = false;
    G197N_0079C5C0_0079C5C0 *n = list->head->next;
    for (;;)
    {
        if (n == list->head)
        {
            break;
            res = false;
        }
        G197Ch_0079C5C0_0079C5C0 *c = n->item;
        G197Ch_0079C5C0_0079C5C0 * c_10 = c;
        if (c_10->M11C() && !c_10->M10C(0x200000) && c_10->M0F8(x, y))
        {
            res = true;
            break;
        }
        n = n->next;
    }
    Unlock_0099D3D2_0079C5C0(list);
    return res;
}
#pragma code_seg()


