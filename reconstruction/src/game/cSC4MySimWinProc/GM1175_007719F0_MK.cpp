typedef unsigned int uint;
typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;
/* WARNING: Removing unreachable block (ram,0x0076fba8) */ void __fastcall FUN_0076f7c0(int *arg1);
void __fastcall FUN_007719f0(int arg1);
void RZSTLFree(void *block);
uint FUN_009afcfe(...);
uint FUN_009afd9d(...);
extern unsigned char PTR_FUN_00a80810;


struct V0 { virtual int s0(); virtual int s1(); virtual int s2(); virtual int s3(); virtual int s4(); virtual int s5(); virtual int s6(); virtual int s7(); virtual int s8(); virtual int s9(); virtual int s10(); virtual int s11(); virtual int s12(); virtual int s13(); virtual int s14(); virtual int s15(); virtual int s16(); virtual int s17(); virtual int s18(); virtual int s19(); virtual int s20(); virtual int s21(); virtual int s22(); virtual int s23(); virtual int s24(); virtual int s25(); virtual int s26(); virtual int s27(); virtual int s28(); virtual int s29(); virtual int s30(); virtual int s31(); virtual int s32(); virtual int s33(); virtual int s34(); virtual int s35(); virtual int s36(); virtual int s37(); virtual int s38(); virtual int s39(); virtual int s40(); virtual int s41(); virtual int s42(); virtual int s43(); virtual int s44(); virtual int s45(); virtual int s46(); virtual int s47(); virtual int s48(); virtual int s49(); virtual int s50(); virtual int s51(); virtual int s52(); virtual int s53(); virtual int s54(); virtual int s55(); virtual int s56(); virtual int s57(); virtual int s58(); virtual int s59(); virtual int s60(); virtual int s61(); virtual int s62(); virtual int s63(); virtual int s64(); virtual int s65(); virtual int s66(); virtual int s67(); virtual int s68(); virtual int s69(); virtual int s70(); virtual int s71(); virtual int s72(); virtual int s73(); virtual int s74(); virtual int s75(); virtual int s76(); virtual int s77(); virtual int s78(); virtual int s79(); virtual int s80(); virtual int s81(); virtual int s82(); virtual int s83(); virtual int s84(); virtual int s85(); virtual int s86(); virtual int s87(); virtual int s88(); virtual int s89(); virtual int s90(); virtual int s91(); virtual int s92(); virtual int s93(); virtual int s94(); virtual int s95(); virtual int s96(); virtual int s97(); virtual int s98(); virtual int s99(); virtual int s100(); virtual int s101(); virtual int s102(); virtual int s103(); virtual int s104(); virtual int s105(); virtual int s106(); virtual int s107(); virtual int s108(); virtual int s109(); virtual int s110(); virtual int s111(); virtual int s112(); virtual int s113(); virtual int s114(); virtual int s115(); virtual int s116(); virtual int s117(); virtual int s118(); virtual int s119(); virtual int s120(); virtual int s121(); virtual int s122(); virtual int s123(); virtual int s124(); virtual int s125(); virtual int s126(); virtual int s127(); };
#define VC0(o,n) ((V0*)(o))->s##n()

struct S40ae00_946 { void F(int); };
struct S771940_946 { void F(int, int, int); };
#pragma code_seg(".text$007719F0")
void __fastcall FUN_007719f0(int arg1)
{

    uint u1;
    int *pi3;
    char c2;
    unsigned int u4;
    unsigned int u5;
    unsigned int u6;
    struct { unsigned char **vt; int b; int e; int c; int m; } str;
    pi3 = (int *)VC0(*(int **)(arg1 + 0x10),3);
    u4 = VC0(pi3,11);
    pi3 = (int *)VC0(*(int **)(arg1 + 0x10),3);
    u5 = VC0(pi3,11);
    FUN_009afcfe(u5,0xca1f1d9c,1,0);
    FUN_009afcfe(u5,0xea1f1e4d,0,0);
    FUN_009afcfe(u5,0xaa1f1ec5,0,0);
    FUN_009afcfe(u5,0xea1f1e5e,0,0);
    FUN_009afcfe(u5,0x6a61e29f,0,0);
    FUN_009afcfe(u5,0xabbaa2d3,0,0);
    u5 = *(unsigned int *)(arg1 + 0x48);
    u1 = *(uint *)(arg1 + 0x4c);
    FUN_0076f7c0((int *)arg1);
    pi3 = *(int **)(arg1 + 0x1c + *(int *)(arg1 + 0x48) * 4);
    if (pi3 == (int *)0x0)
    {
        return;
    }
    c2 = VC0(pi3,20);
    if ('\0' != c2)
    {
        pi3 = (int *)VC0(*(int **)(arg1 + 0x1c + *(int *)(arg1 + 0x48) * 4),3);
        u6 = VC0(pi3,8);
        ((S40ae00_946 *)&str)->F(u6);
        FUN_009afd9d(u4,0xaa1f1e6a,&str);
        FUN_009afd9d(u4,0xaa1f1e7b,&str);
        FUN_009afd9d(u4,0x8a1f1efa,&str);
        FUN_009afd9d(u4,0x8a1f1eff,&str);
        if (*(uint *)(arg1 + 0x4c) > u1)
        {
            ((S771940_946 *)arg1)->F(u5,1,0);
        }
        str.vt = (unsigned char ** )(&PTR_FUN_00a80810);
        if (str.b != 0)
        {
            RZSTLFree((void *)str.b);
        }
    }
    return;
}
#pragma code_seg()








