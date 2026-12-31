typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
int FUN_005d99a0(...);
int FUN_005da580(...);
extern unsigned char DAT_00b09904;
extern unsigned char DAT_00b09908;
extern unsigned char DAT_00b0990c;
extern unsigned char DAT_00b09a04;
extern unsigned char DAT_00b09a08;
extern unsigned char DAT_00b09a0c;
extern unsigned char DAT_00b21b00;
extern unsigned char DAT_00b21b0c;
extern unsigned char DAT_00b43cf4;
extern unsigned char DAT_00b43d1c;
extern unsigned char DAT_00b43d5c;
extern unsigned char DAT_00b43dc4;
extern unsigned char PTR_FUN_00a94818;
extern unsigned char PTR_FUN_00a94828;
extern unsigned char PTR_FUN_00a94840;
extern unsigned char PTR_FUN_00a94850;
extern unsigned char PTR_FUN_00a94a0c;
extern unsigned char PTR_FUN_00a94a1c;
extern unsigned char PTR_FUN_00a94a30;
extern unsigned char PTR_FUN_00a94a94;
extern unsigned char PTR_FUN_00a94ab0;
extern unsigned char PTR_FUN_00a94b38;


struct V1 { virtual int s0(int); virtual int s1(int); virtual int s2(int); virtual int s3(int); virtual int s4(int); virtual int s5(int); virtual int s6(int); virtual int s7(int); virtual int s8(int); virtual int s9(int); virtual int s10(int); virtual int s11(int); virtual int s12(int); virtual int s13(int); virtual int s14(int); virtual int s15(int); virtual int s16(int); virtual int s17(int); virtual int s18(int); virtual int s19(int); virtual int s20(int); virtual int s21(int); virtual int s22(int); virtual int s23(int); virtual int s24(int); virtual int s25(int); virtual int s26(int); virtual int s27(int); virtual int s28(int); virtual int s29(int); virtual int s30(int); virtual int s31(int); virtual int s32(int); virtual int s33(int); virtual int s34(int); virtual int s35(int); virtual int s36(int); virtual int s37(int); virtual int s38(int); virtual int s39(int); virtual int s40(int); virtual int s41(int); virtual int s42(int); virtual int s43(int); virtual int s44(int); virtual int s45(int); virtual int s46(int); virtual int s47(int); virtual int s48(int); virtual int s49(int); virtual int s50(int); virtual int s51(int); virtual int s52(int); virtual int s53(int); virtual int s54(int); virtual int s55(int); virtual int s56(int); virtual int s57(int); virtual int s58(int); virtual int s59(int); virtual int s60(int); virtual int s61(int); virtual int s62(int); virtual int s63(int); virtual int s64(int); virtual int s65(int); virtual int s66(int); virtual int s67(int); virtual int s68(int); virtual int s69(int); virtual int s70(int); virtual int s71(int); virtual int s72(int); virtual int s73(int); virtual int s74(int); virtual int s75(int); virtual int s76(int); virtual int s77(int); virtual int s78(int); virtual int s79(int); virtual int s80(int); virtual int s81(int); virtual int s82(int); virtual int s83(int); virtual int s84(int); virtual int s85(int); virtual int s86(int); virtual int s87(int); virtual int s88(int); virtual int s89(int); virtual int s90(int); virtual int s91(int); virtual int s92(int); virtual int s93(int); virtual int s94(int); virtual int s95(int); virtual int s96(int); virtual int s97(int); virtual int s98(int); virtual int s99(int); virtual int s100(int); virtual int s101(int); virtual int s102(int); virtual int s103(int); virtual int s104(int); virtual int s105(int); virtual int s106(int); virtual int s107(int); virtual int s108(int); virtual int s109(int); virtual int s110(int); virtual int s111(int); virtual int s112(int); virtual int s113(int); virtual int s114(int); virtual int s115(int); virtual int s116(int); virtual int s117(int); virtual int s118(int); virtual int s119(int); virtual int s120(int); virtual int s121(int); virtual int s122(int); virtual int s123(int); virtual int s124(int); virtual int s125(int); virtual int s126(int); virtual int s127(int); };
#define VC1(o,n,a0) ((V1*)(o))->s##n((int)(a0))

#pragma code_seg(".text$004FB5B0")
struct G929_TN { int c; G929_TN* parent; G929_TN* left; G929_TN* right; int k; int v; };
struct G929_LN { G929_LN* next; G929_LN* prev; char d[0xc]; unsigned char b; };
struct G929_AM { char Write(int*); };
struct G929_ST { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(unsigned char); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17(); virtual char s18(); };
// Offsets are counted from the interface part at +8 of the object, where "this" points.
class cSC4AircraftManager_004FB5B0 : public G929_AM
{
public:
  bool Write(int *arg2);

  char unknown_0x000[0xa80];
  G929_TN*unknown_0xa80;
  unsigned int unknown_0xa84;
  char unknown_0xa88[0x4];
  G929_LN*unknown_0xa8c;
};

bool cSC4AircraftManager_004FB5B0::Write(int *arg2)
{
    VC1(arg2,7,5);
    if (G929_AM::Write(arg2))
    {
        VC1(arg2,9,unknown_0xa84);
        G929_TN* hd = unknown_0xa80;
        G929_TN* n = hd->left;
        if (n != hd)
        {
            do
            {
                int v = n->v;
                FUN_005d99a0(arg2, n->k);
                FUN_005d99a0(arg2, v);
                G929_TN* p = n;
                if (n->right != 0)
                {
                    p = n->right;
                    while (p->left != 0)
                        p = p->left;
                }
                else
                {
                    G929_TN* y = n->parent;
                    while (p == y->right)
                    {
                        p = y;
                        y = y->parent;
                    }
                    if (p->right != y)
                        p = y;
                }
                n = p;
            }
            while (n != unknown_0xa80);
        }
        int cnt = 0;
        G929_LN* lh = unknown_0xa8c;
        for (G929_LN* q = lh->next; q != lh; q = q->next)
            cnt++;
        VC1(arg2,9,cnt);
        G929_LN* e = (unknown_0xa8c)->next;
        if (e != unknown_0xa8c)
        {
            do
            {
                char* d = e->d;
                FUN_005da580(arg2, d);
                ((G929_ST*)arg2)->s5(((unsigned char*)d)[0xc]);
                e = e->next;
            }
            while (e != unknown_0xa8c);
        }
    }
    return ((G929_ST*)arg2)->s18() == 0;
}
#pragma code_seg()









