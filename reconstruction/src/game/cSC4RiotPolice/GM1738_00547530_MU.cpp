#include <vector>
struct Key54_00547530 { unsigned t, g, i; };
struct Mdl54_00547530 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual int S11(); virtual int S12(); };
struct BehA54_00547530 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual int State(); };
struct BehB54_00547530 { virtual void bb_00547530(); };
struct Beh54_00547530 : BehA54_00547530, BehB54_00547530 {};
struct Rand54_00547530 { unsigned FUN_00913a06(unsigned n); };
extern Rand54_00547530 DAT_00b21d78_00547530;
extern int DAT_00a9ae80_00547530[];
extern unsigned DAT_00a9ae38_00547530[];
struct cSC4RiotPolice_00547530 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual bool S31_00547530(int f);
    char pad_u1[0x10c];
    std::vector<Mdl54_00547530*> v;
    char pad_0x4[0x158 - 4];
    Beh54_00547530* beh;
    int p274;
    unsigned char m278, m279, m27a;
    bool DoAnimationTick_00544580_00547530(int a, int b);
    void FUN_00546d20_00547530(unsigned msg, BehB54_00547530* p, int v, int a, int b, int c);
    void FUN_0050e620_00547530(Mdl54_00547530* m, const Key54_00547530& k);
    bool DoAnimationTick(int a, int b);
};
#pragma code_seg(".text$00547530")
bool cSC4RiotPolice_00547530::DoAnimationTick(int a, int b)
{
    bool r = DoAnimationTick_00544580_00547530(a, b);
    if (S31_00547530(1))
    {
        if (beh->State() != 5)
            FUN_00546d20_00547530(0x8a0f3f7b, beh, DAT_00a9ae80_00547530[m278], 0, 0, 0);
    }
    else
    {
        if (beh->State() == 1 && !v.empty())
        {
            Mdl54_00547530* m = v.front();
            int lim = m->S12() - 1;
            if (m->S11() >= lim)
            {
                Key54_00547530 k;
                unsigned rnd = DAT_00b21d78_00547530.FUN_00913a06(3);
                k.i = DAT_00a9ae38_00547530[(unsigned char)(m27a * 3 + rnd)];
                k.t = 0x5ad0e817;
                k.g = 0xbadb57f1;
                FUN_0050e620_00547530(m, k);
            }
        }
    }
    return r;
}
#pragma code_seg()
