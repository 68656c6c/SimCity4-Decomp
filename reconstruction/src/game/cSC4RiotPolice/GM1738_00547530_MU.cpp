//@@block 00547530
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V2 V1 V1
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#include <vector>
struct Key54_00547530 { unsigned t, g, i; };
struct Mdl54_00547530 { V4 V1 V4 V2 virtual int S11(); virtual int S12(); };
struct BehA54_00547530 { V16 V4 V4 V2 virtual int State(); };
struct BehB54_00547530 { virtual void bb_00547530(); };
struct Beh54_00547530 : BehA54_00547530, BehB54_00547530 {};
struct Rand54_00547530 { unsigned FUN_00913a06(unsigned n); };
extern Rand54_00547530 DAT_00b21d78_00547530;
extern int DAT_00a9ae80_00547530[];
extern unsigned DAT_00a9ae38_00547530[];
struct cSC4RiotPolice_00547530 {
    V16 V4 V4 V4 V2 V1 virtual bool S31_00547530(int f);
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
