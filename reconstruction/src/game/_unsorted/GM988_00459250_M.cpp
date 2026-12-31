typedef unsigned int uint; typedef unsigned short ushort;
typedef unsigned bool undefined;
typedef unsigned char uchar;
typedef int code(...);
 typedef unsigned short wchar_t;
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */ undefined * __fastcall FUN_00459250(int arg1);
uint FUN_00a7ade0(...);
extern undefined DAT_00b214b0;
extern undefined DAT_00b214ba;
extern undefined DAT_00b214bc;
extern undefined DAT_00b214c0;
extern undefined DAT_00b214c8;
extern undefined DAT_00b214f0;
extern undefined DAT_00b43d68;
extern undefined _DAT_00b214b0;
extern undefined _DAT_00b214b4;
extern undefined _DAT_00b214b8;
extern undefined _DAT_00b214c4;
extern undefined _DAT_00b214cc;
extern undefined _DAT_00b214d0;
extern undefined _DAT_00b214d4;
extern undefined _DAT_00b214d8;
extern undefined _DAT_00b214e0;
extern undefined _DAT_00b214e4;
extern undefined _DAT_00b214e8;
extern undefined _DAT_00b214ec;

/* mac: cGZWinLuaScriptView::GetScriptNameList (mac 00455524, fp) */

struct V1 { virtual int s0(int); virtual int s1(int); virtual int s2(int); virtual int s3(int); virtual int s4(int); virtual int s5(int); virtual int s6(int); virtual int s7(int); virtual int s8(int); virtual int s9(int); virtual int s10(int); virtual int s11(int); virtual int s12(int); virtual int s13(int); virtual int s14(int); virtual int s15(int); virtual int s16(int); virtual int s17(int); virtual int s18(int); virtual int s19(int); virtual int s20(int); virtual int s21(int); virtual int s22(int); virtual int s23(int); virtual int s24(int); virtual int s25(int); virtual int s26(int); virtual int s27(int); virtual int s28(int); virtual int s29(int); virtual int s30(int); virtual int s31(int); virtual int s32(int); virtual int s33(int); virtual int s34(int); virtual int s35(int); virtual int s36(int); virtual int s37(int); virtual int s38(int); virtual int s39(int); virtual int s40(int); virtual int s41(int); virtual int s42(int); virtual int s43(int); virtual int s44(int); virtual int s45(int); virtual int s46(int); virtual int s47(int); virtual int s48(int); virtual int s49(int); virtual int s50(int); virtual int s51(int); virtual int s52(int); virtual int s53(int); virtual int s54(int); virtual int s55(int); virtual int s56(int); virtual int s57(int); virtual int s58(int); virtual int s59(int); virtual int s60(int); virtual int s61(int); virtual int s62(int); virtual int s63(int); virtual int s64(int); virtual int s65(int); virtual int s66(int); virtual int s67(int); virtual int s68(int); virtual int s69(int); virtual int s70(int); virtual int s71(int); virtual int s72(int); virtual int s73(int); virtual int s74(int); virtual int s75(int); virtual int s76(int); virtual int s77(int); virtual int s78(int); virtual int s79(int); virtual int s80(int); virtual int s81(int); virtual int s82(int); virtual int s83(int); virtual int s84(int); virtual int s85(int); virtual int s86(int); virtual int s87(int); virtual int s88(int); virtual int s89(int); virtual int s90(int); virtual int s91(int); virtual int s92(int); virtual int s93(int); virtual int s94(int); virtual int s95(int); virtual int s96(int); virtual int s97(int); virtual int s98(int); virtual int s99(int); virtual int s100(int); virtual int s101(int); virtual int s102(int); virtual int s103(int); virtual int s104(int); virtual int s105(int); virtual int s106(int); virtual int s107(int); virtual int s108(int); virtual int s109(int); virtual int s110(int); virtual int s111(int); virtual int s112(int); virtual int s113(int); virtual int s114(int); virtual int s115(int); virtual int s116(int); virtual int s117(int); virtual int s118(int); virtual int s119(int); virtual int s120(int); virtual int s121(int); virtual int s122(int); virtual int s123(int); virtual int s124(int); virtual int s125(int); virtual int s126(int); virtual int s127(int); };
#define VC1(o,n,a0) ((V1*)(o))->s##n((int)(a0))

short _atexit(...);
#pragma code_seg(".text$00459250")
  undefined * __fastcall FUN_00459250(int arg1)
{
    if ((int)(DAT_00b43d68) != (int)((int *)0x0))
    {
        undefined *pu1;
        pu1 = (undefined *)VC1(*(uint**)&DAT_00b43d68,39,*(unsigned int *)(arg1 + 0x38));
        return pu1;
    }
    if ((DAT_00b214f0 & 1) != 0)
    {
        return &DAT_00b214b0;
    }
    DAT_00b214f0 = DAT_00b214f0 | 1;
    // KEEP-WORSE
    *(uint*)&_DAT_00b214b0 = 0;
    *(uint*)&_DAT_00b214b4 = 0;
    *(ushort*)&_DAT_00b214b8 = 0;
    *(uchar*)&DAT_00b214ba = 0;
    *(uint*)&DAT_00b214bc = 0;
    *(uint*)&DAT_00b214c0 = 0;
    *(uint*)&_DAT_00b214c4 = 0;
    *(uchar*)&DAT_00b214c8 = 0;
    *(uint*)&_DAT_00b214cc = 0;
    *(uint*)&_DAT_00b214e0 = 0;
    *(uint*)&_DAT_00b214e4 = 0;
    *(uint*)&_DAT_00b214e8 = 0;
    *(uint*)&_DAT_00b214ec = 0;
    *(float*)&_DAT_00b214d8 = 0.0f;
    *(float*)&_DAT_00b214d4 = 0.0f;
    *(float*)&_DAT_00b214d0 = 0.0f;
    _atexit(FUN_00a7ade0);
    return &DAT_00b214b0;
}
#pragma code_seg()





