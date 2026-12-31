typedef unsigned int uint;
typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;
void __fastcall FUN_007ef200(int arg1);
uint FUN_00527180(...);
uint FUN_00764b70(...);
uint FUN_007695f0(...);
uint FUN_0076b750(...);
uint FUN_0076ed10(...);
uint FUN_00772a70(...);
uint FUN_007ede50(...);

/* mac: cSC4View3DWin::InvokeCatalogItemCommand (mac 00529dce, const) */

struct V0 { virtual int s0(); virtual int s1(); virtual int s2(); virtual int s3(); virtual int s4(); virtual int s5(); virtual int s6(); virtual int s7(); virtual int s8(); virtual int s9(); virtual int s10(); virtual int s11(); virtual int s12(); virtual int s13(); virtual int s14(); virtual int s15(); virtual int s16(); virtual int s17(); virtual int s18(); virtual int s19(); virtual int s20(); virtual int s21(); virtual int s22(); virtual int s23(); virtual int s24(); virtual int s25(); virtual int s26(); virtual int s27(); virtual int s28(); virtual int s29(); virtual int s30(); virtual int s31(); virtual int s32(); virtual int s33(); virtual int s34(); virtual int s35(); virtual int s36(); virtual int s37(); virtual int s38(); virtual int s39(); virtual int s40(); virtual int s41(); virtual int s42(); virtual int s43(); virtual int s44(); virtual int s45(); virtual int s46(); virtual int s47(); virtual int s48(); virtual int s49(); virtual int s50(); virtual int s51(); virtual int s52(); virtual int s53(); virtual int s54(); virtual int s55(); virtual int s56(); virtual int s57(); virtual int s58(); virtual int s59(); virtual int s60(); virtual int s61(); virtual int s62(); virtual int s63(); virtual int s64(); virtual int s65(); virtual int s66(); virtual int s67(); virtual int s68(); virtual int s69(); virtual int s70(); virtual int s71(); virtual int s72(); virtual int s73(); virtual int s74(); virtual int s75(); virtual int s76(); virtual int s77(); virtual int s78(); virtual int s79(); virtual int s80(); virtual int s81(); virtual int s82(); virtual int s83(); virtual int s84(); virtual int s85(); virtual int s86(); virtual int s87(); virtual int s88(); virtual int s89(); virtual int s90(); virtual int s91(); virtual int s92(); virtual int s93(); virtual int s94(); virtual int s95(); virtual int s96(); virtual int s97(); virtual int s98(); virtual int s99(); virtual int s100(); virtual int s101(); virtual int s102(); virtual int s103(); virtual int s104(); virtual int s105(); virtual int s106(); virtual int s107(); virtual int s108(); virtual int s109(); virtual int s110(); virtual int s111(); virtual int s112(); virtual int s113(); virtual int s114(); virtual int s115(); virtual int s116(); virtual int s117(); virtual int s118(); virtual int s119(); virtual int s120(); virtual int s121(); virtual int s122(); virtual int s123(); virtual int s124(); virtual int s125(); virtual int s126(); virtual int s127(); };
struct V1 { virtual int s0(int); virtual int s1(int); virtual int s2(int); virtual int s3(int); virtual int s4(int); virtual int s5(int); virtual int s6(int); virtual int s7(int); virtual int s8(int); virtual int s9(int); virtual int s10(int); virtual int s11(int); virtual int s12(int); virtual int s13(int); virtual int s14(int); virtual int s15(int); virtual int s16(int); virtual int s17(int); virtual int s18(int); virtual int s19(int); virtual int s20(int); virtual int s21(int); virtual int s22(int); virtual int s23(int); virtual int s24(int); virtual int s25(int); virtual int s26(int); virtual int s27(int); virtual int s28(int); virtual int s29(int); virtual int s30(int); virtual int s31(int); virtual int s32(int); virtual int s33(int); virtual int s34(int); virtual int s35(int); virtual int s36(int); virtual int s37(int); virtual int s38(int); virtual int s39(int); virtual int s40(int); virtual int s41(int); virtual int s42(int); virtual int s43(int); virtual int s44(int); virtual int s45(int); virtual int s46(int); virtual int s47(int); virtual int s48(int); virtual int s49(int); virtual int s50(int); virtual int s51(int); virtual int s52(int); virtual int s53(int); virtual int s54(int); virtual int s55(int); virtual int s56(int); virtual int s57(int); virtual int s58(int); virtual int s59(int); virtual int s60(int); virtual int s61(int); virtual int s62(int); virtual int s63(int); virtual int s64(int); virtual int s65(int); virtual int s66(int); virtual int s67(int); virtual int s68(int); virtual int s69(int); virtual int s70(int); virtual int s71(int); virtual int s72(int); virtual int s73(int); virtual int s74(int); virtual int s75(int); virtual int s76(int); virtual int s77(int); virtual int s78(int); virtual int s79(int); virtual int s80(int); virtual int s81(int); virtual int s82(int); virtual int s83(int); virtual int s84(int); virtual int s85(int); virtual int s86(int); virtual int s87(int); virtual int s88(int); virtual int s89(int); virtual int s90(int); virtual int s91(int); virtual int s92(int); virtual int s93(int); virtual int s94(int); virtual int s95(int); virtual int s96(int); virtual int s97(int); virtual int s98(int); virtual int s99(int); virtual int s100(int); virtual int s101(int); virtual int s102(int); virtual int s103(int); virtual int s104(int); virtual int s105(int); virtual int s106(int); virtual int s107(int); virtual int s108(int); virtual int s109(int); virtual int s110(int); virtual int s111(int); virtual int s112(int); virtual int s113(int); virtual int s114(int); virtual int s115(int); virtual int s116(int); virtual int s117(int); virtual int s118(int); virtual int s119(int); virtual int s120(int); virtual int s121(int); virtual int s122(int); virtual int s123(int); virtual int s124(int); virtual int s125(int); virtual int s126(int); virtual int s127(int); };
#define VC0(o,n) ((V0*)(o))->s##n()
#define VC1(o,n,a0) ((V1*)(o))->s##n((int)(a0))

struct Vec7EF { void FUN_00527180(unsigned int, unsigned int); };
struct Sub7EF { void FUN_00772a70(); void FUN_0076ed10(); void FUN_0076b750(); void FUN_007695f0(); void FUN_00764b70(); void FUN_007ede50(); };
#define S7EF(off) (*(Sub7EF **)(arg1 + (off)))
#pragma code_seg(".text$007EF200")
void __fastcall FUN_007ef200(int arg1)
{
    unsigned int *pu1;
    unsigned int u2;
    int *pi3;
    unsigned int *pu4;
    int i5;
    if (*(int *)(arg1 + 0x18c) != 0)
    {
        VC1(*(int **)(arg1 + 0x10),23,*(int *)(arg1 + 0x18c));
        VC0(*(int **)(arg1 + 0x18c),5);
        VC0(*(int **)(arg1 + 0x18c),2);
        *(unsigned int *)(arg1 + 0x18c) = 0;
    }
    if (*(int **)(arg1 + 400) != (int *)0x0)
    {
        VC0(*(int **)(arg1 + 400),2);
        *(unsigned int *)(arg1 + 400) = 0;
    }
    if (*(int *)(arg1 + 0x194) != 0)
    {
        VC1(*(int **)(arg1 + 0x10),23,*(int *)(arg1 + 0x194));
        VC0(*(int **)(arg1 + 0x194),5);
        VC0(*(int **)(arg1 + 0x194),2);
        *(unsigned int *)(arg1 + 0x194) = 0;
    }
    pu1 = *(unsigned int **)(arg1 + 0x19c);
    for (pu4 = *(unsigned int **)(arg1 + 0x198); pu4 != pu1; pu4 = pu4 + 1)
    {
        pi3 = (int *)*pu4;
        VC1(pi3,117,arg1 + 8);
        VC1(*(int **)(arg1 + 0x10),23,pi3);
        VC0(pi3,5);
    }
    ((Vec7EF*)(arg1 + 0x198))->FUN_00527180(*(unsigned int *)(arg1 + 0x198),*(unsigned int *)(arg1 + 0x19c));
    pi3 = (int *)(arg1 + 0x1e0);
    i5 = 5;
    do
    {
        if ((int *)*pi3 != (int *)0x0)
        {
            VC0((int *)*pi3,2);
            *pi3 = 0;
        }
        pi3 = pi3 + 1;
        i5 = i5 + -1;
    }
    while (i5 != 0);
    if (S7EF(0x2dc) != 0)
    {
        S7EF(0x2dc)->FUN_00772a70();
        VC0(*(int **)(arg1 + 0x2dc),2);
        *(unsigned int *)(arg1 + 0x2dc) = 0;
    }
    if (S7EF(0x2e4) != 0)
    {
        S7EF(0x2e4)->FUN_0076ed10();
        VC0(*(int **)(arg1 + 0x2e4),2);
        *(unsigned int *)(arg1 + 0x2e4) = 0;
    }
    if (*(int **)(arg1 + 0x2d8) != (int *)0x0)
    {
        VC0(*(int **)(arg1 + 0x2d8),2);
        *(unsigned int *)(arg1 + 0x2d8) = 0;
    }
    if (*(int **)(arg1 + 0x2ec) != (int *)0x0)
    {
        VC0(*(int **)(arg1 + 0x2ec),5);
        VC0(*(int **)(arg1 + 0x2ec),2);
        *(unsigned int *)(arg1 + 0x2ec) = 0;
    }
    if (*(int **)(arg1 + 0x2f0) != (int *)0x0)
    {
        VC0(*(int **)(arg1 + 0x2f0),2);
        *(unsigned int *)(arg1 + 0x2f0) = 0;
    }
    if (*(int *)(arg1 + 0x30c) != 0)
    {
        VC1(*(int **)(arg1 + 0x10),23,*(int *)(arg1 + 0x30c));
        VC0(*(int **)(arg1 + 0x30c),5);
        pi3 = *(int **)(arg1 + 0x30c);
        if ((int *)0x0 != pi3)
        {
            *(unsigned int *)(arg1 + 0x30c) = 0;
            VC0(pi3,2);
        }
    }
    if (*(int *)(arg1 + 0x300) != 0)
    {
        VC1(*(int **)(arg1 + 0x10),23,*(int *)(arg1 + 0x300));
        VC0(*(int **)(arg1 + 0x300),5);
        pi3 = *(int **)(arg1 + 0x300);
        if (pi3 != (int *)0x0)
        {
            *(unsigned int *)(arg1 + 0x300) = 0;
            VC0(pi3,2);
        }
    }
    if (*(int *)(arg1 + 0x304) != 0)
    {
        VC1(*(int **)(arg1 + 0x10),23,*(int *)(arg1 + 0x304));
        VC0(*(int **)(arg1 + 0x304),5);
        pi3 = *(int **)(arg1 + 0x304);
        if (pi3 != (int *)0x0)
        {
            *(unsigned int *)(arg1 + 0x304) = 0;
            VC0(pi3,2);
        }
    }
    if (*(int *)(arg1 + 0x308) != 0)
    {
        VC1(*(int **)(arg1 + 0x10),23,*(int *)(arg1 + 0x308));
        VC0(*(int **)(arg1 + 0x308),5);
        pi3 = *(int **)(arg1 + 0x308);
        if (pi3 != (int *)0x0)
        {
            *(unsigned int *)(arg1 + 0x308) = 0;
            VC0(pi3,2);
        }
    }
    if (S7EF(0x2f8) != 0)
    {
        S7EF(0x2f8)->FUN_0076b750();
        pi3 = *(int **)(arg1 + 0x2f8);
        if (pi3 != (int *)0x0)
        {
            *(unsigned int *)(arg1 + 0x2f8) = 0;
            VC0(pi3,2);
        }
    }
    if (S7EF(0x2fc) != 0)
    {
        S7EF(0x2fc)->FUN_007695f0();
        pi3 = *(int **)(arg1 + 0x2fc);
        if (pi3 != (int *)0x0)
        {
            *(unsigned int *)(arg1 + 0x2fc) = 0;
            VC0(pi3,2);
        }
    }
    if (S7EF(0x2e8) != 0)
    {
        S7EF(0x2e8)->FUN_00764b70();
        VC0(*(int **)(arg1 + 0x2e8),2);
        *(unsigned int *)(arg1 + 0x2e8) = 0;
    }
    if (*(int **)(arg1 + 0x310) != (int *)0x0)
    {
        VC1(*(int **)(arg1 + 0x10),23,VC0(*(int **)(arg1 + 0x310),3));
        pi3 = (int *)VC0(*(int **)(arg1 + 0x310),3);
        VC0(pi3,5);
        VC0(*(int **)(arg1 + 0x310),2);
        *(unsigned int *)(arg1 + 0x310) = 0;
    }
    if (*(int **)(arg1 + 0x314) != (int *)0x0)
    {
        VC1(*(int **)(arg1 + 0x10),23,VC0(*(int **)(arg1 + 0x314),3));
        pi3 = (int *)VC0(*(int **)(arg1 + 0x314),3);
        VC0(pi3,5);
        VC0(*(int **)(arg1 + 0x314),2);
        *(unsigned int *)(arg1 + 0x314) = 0;
    }
    if (*(int **)(arg1 + 0x318) != (int *)0x0)
    {
        VC1(*(int **)(arg1 + 0x10),23,VC0(*(int **)(arg1 + 0x318),3));
        pi3 = (int *)VC0(*(int **)(arg1 + 0x318),3);
        VC0(pi3,5);
        VC0(*(int **)(arg1 + 0x318),2);
        *(unsigned int *)(arg1 + 0x318) = 0;
    }
    if (*(int **)(arg1 + 0x3d8) != (int *)0x0)
    {
        VC1((int *)(arg1 + 0xc),16,VC0(*(int **)(arg1 + 0x3d8),3));
        pi3 = *(int **)(arg1 + 0x3d8);
        if (pi3 != (int *)0x0)
        {
            *(unsigned int *)(arg1 + 0x3d8) = 0;
            VC0(pi3,2);
        }
    }
    pi3 = *(int **)(arg1 + 0x3d0);
    if (pi3 != (int *)0x0)
    {
        *(unsigned int *)(arg1 + 0x3d0) = 0;
        VC0(pi3,2);
    }
    pi3 = *(int **)(arg1 + 0x3d4);
    if (pi3 != (int *)0x0)
    {
        *(unsigned int *)(arg1 + 0x3d4) = 0;
        VC0(pi3,2);
    }
    ((Sub7EF *)(arg1 + 0x3dc))->FUN_007ede50();
    pi3 = *(int **)(arg1 + 0x3e0);
    if (pi3 != (int *)0x0)
    {
        *(unsigned int *)(arg1 + 0x3e0) = 0;
        VC0(pi3,2);
    }
    VC0(*(int **)(arg1 + 0x31c),6);
    VC0(*(int **)(arg1 + 0x31c),2);
    *(unsigned int *)(arg1 + 0x31c) = 0;
    return;
}
#pragma code_seg()




