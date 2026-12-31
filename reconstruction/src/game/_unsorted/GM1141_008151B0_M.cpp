typedef unsigned int uint;
typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;
char __fastcall FUN_008151b0(int arg1);
unsigned int  FUN_00816990(int arg1);
void RZSTLFree(void *block);
uint FUN_009133da(...);
extern unsigned char DAT_00abf6b8;
extern unsigned char DAT_00abf6be;
extern unsigned char PTR_FUN_00a80810;
typedef uint __time32_t;


struct V0 { virtual int s0(); virtual int s1(); virtual int s2(); virtual int s3(); virtual int s4(); virtual int s5(); virtual int s6(); virtual int s7(); virtual int s8(); virtual int s9(); virtual int s10(); virtual int s11(); virtual int s12(); virtual int s13(); virtual int s14(); virtual int s15(); virtual int s16(); virtual int s17(); virtual int s18(); virtual int s19(); virtual int s20(); virtual int s21(); virtual int s22(); virtual int s23(); virtual int s24(); virtual int s25(); virtual int s26(); virtual int s27(); virtual int s28(); virtual int s29(); virtual int s30(); virtual int s31(); virtual int s32(); virtual int s33(); virtual int s34(); virtual int s35(); virtual int s36(); virtual int s37(); virtual int s38(); virtual int s39(); virtual int s40(); virtual int s41(); virtual int s42(); virtual int s43(); virtual int s44(); virtual int s45(); virtual int s46(); virtual int s47(); virtual int s48(); virtual int s49(); virtual int s50(); virtual int s51(); virtual int s52(); virtual int s53(); virtual int s54(); virtual int s55(); virtual int s56(); virtual int s57(); virtual int s58(); virtual int s59(); virtual int s60(); virtual int s61(); virtual int s62(); virtual int s63(); virtual int s64(); virtual int s65(); virtual int s66(); virtual int s67(); virtual int s68(); virtual int s69(); virtual int s70(); virtual int s71(); virtual int s72(); virtual int s73(); virtual int s74(); virtual int s75(); virtual int s76(); virtual int s77(); virtual int s78(); virtual int s79(); virtual int s80(); virtual int s81(); virtual int s82(); virtual int s83(); virtual int s84(); virtual int s85(); virtual int s86(); virtual int s87(); virtual int s88(); virtual int s89(); virtual int s90(); virtual int s91(); virtual int s92(); virtual int s93(); virtual int s94(); virtual int s95(); virtual int s96(); virtual int s97(); virtual int s98(); virtual int s99(); virtual int s100(); virtual int s101(); virtual int s102(); virtual int s103(); virtual int s104(); virtual int s105(); virtual int s106(); virtual int s107(); virtual int s108(); virtual int s109(); virtual int s110(); virtual int s111(); virtual int s112(); virtual int s113(); virtual int s114(); virtual int s115(); virtual int s116(); virtual int s117(); virtual int s118(); virtual int s119(); virtual int s120(); virtual int s121(); virtual int s122(); virtual int s123(); virtual int s124(); virtual int s125(); virtual int s126(); virtual int s127(); };
struct V1 { virtual int s0(int); virtual int s1(int); virtual int s2(int); virtual int s3(int); virtual int s4(int); virtual int s5(int); virtual int s6(int); virtual int s7(int); virtual int s8(int); virtual int s9(int); virtual int s10(int); virtual int s11(int); virtual int s12(int); virtual int s13(int); virtual int s14(int); virtual int s15(int); virtual int s16(int); virtual int s17(int); virtual int s18(int); virtual int s19(int); virtual int s20(int); virtual int s21(int); virtual int s22(int); virtual int s23(int); virtual int s24(int); virtual int s25(int); virtual int s26(int); virtual int s27(int); virtual int s28(int); virtual int s29(int); virtual int s30(int); virtual int s31(int); virtual int s32(int); virtual int s33(int); virtual int s34(int); virtual int s35(int); virtual int s36(int); virtual int s37(int); virtual int s38(int); virtual int s39(int); virtual int s40(int); virtual int s41(int); virtual int s42(int); virtual int s43(int); virtual int s44(int); virtual int s45(int); virtual int s46(int); virtual int s47(int); virtual int s48(int); virtual int s49(int); virtual int s50(int); virtual int s51(int); virtual int s52(int); virtual int s53(int); virtual int s54(int); virtual int s55(int); virtual int s56(int); virtual int s57(int); virtual int s58(int); virtual int s59(int); virtual int s60(int); virtual int s61(int); virtual int s62(int); virtual int s63(int); virtual int s64(int); virtual int s65(int); virtual int s66(int); virtual int s67(int); virtual int s68(int); virtual int s69(int); virtual int s70(int); virtual int s71(int); virtual int s72(int); virtual int s73(int); virtual int s74(int); virtual int s75(int); virtual int s76(int); virtual int s77(int); virtual int s78(int); virtual int s79(int); virtual int s80(int); virtual int s81(int); virtual int s82(int); virtual int s83(int); virtual int s84(int); virtual int s85(int); virtual int s86(int); virtual int s87(int); virtual int s88(int); virtual int s89(int); virtual int s90(int); virtual int s91(int); virtual int s92(int); virtual int s93(int); virtual int s94(int); virtual int s95(int); virtual int s96(int); virtual int s97(int); virtual int s98(int); virtual int s99(int); virtual int s100(int); virtual int s101(int); virtual int s102(int); virtual int s103(int); virtual int s104(int); virtual int s105(int); virtual int s106(int); virtual int s107(int); virtual int s108(int); virtual int s109(int); virtual int s110(int); virtual int s111(int); virtual int s112(int); virtual int s113(int); virtual int s114(int); virtual int s115(int); virtual int s116(int); virtual int s117(int); virtual int s118(int); virtual int s119(int); virtual int s120(int); virtual int s121(int); virtual int s122(int); virtual int s123(int); virtual int s124(int); virtual int s125(int); virtual int s126(int); virtual int s127(int); };
#define VC0(o,n) ((V0*)(o))->s##n()
#define VC1(o,n,a0) ((V1*)(o))->s##n((int)(a0))

int FID_conflict___time32(...);
#pragma code_seg(".text$008151B0")
struct T815_Thr { char unknown_0x00[8]; void Init(); void Start(void *fn, int arg); void Fini(); };
struct T815_Vec { int b, e, c; void Assign(int b0, int e0, char *al); };
struct T815_Obj { void *vt; T815_Vec v; int x; };
struct T815_Str { void Assign(void *a, void *b); };
struct T815_Self { char F812290(T815_Obj *o); char F813d30(int *a, void *b); };
struct T815_Msg { int *Ctor(); };
char __fastcall FUN_008151b0(int arg1)
{
    char c2;
    int i4;
    __time32_t _Var3;
    int *pi5;
    char loc_21;
    int loc_20;
    union { char loc_1c [8]; T815_Thr thr; };
    T815_Obj o;
    if (*(int *)(arg1 + 0x1b8) != 2)
    {
        *(unsigned char *)(arg1 + 0xa15) = 0;
        return '\0';
    }
    if (!(*(char *)(arg1 + 0xa14) == '\0' || *(char *)(arg1 + 0xa15) != '\0' || *(int *)(arg1 + 0x28) == 0))
    {
        *(unsigned char *)(arg1 + 0xa15) = 1;
        *(unsigned int *)(arg1 + 0x1b8) = 4;
        *(unsigned int *)(arg1 + 0x1bc) = 0x6e;
        thr.Init();
        thr.Start((void *)FUN_00816990,arg1);
        thr.Fini();
        return '\x01';
    }
    *(unsigned int *)(arg1 + 0x1b8) = 4;
    *(unsigned int *)(arg1 + 0x1bc) = 0x6e;
    *(unsigned int *)(arg1 + 0x1c4) = 0x1f8;
    _Var3 = FID_conflict___time32((__time32_t *)0x0);
    *(__time32_t *)(arg1 + 0x1c) = _Var3;
    int *s = (int *)(arg1 + 0x1c8);
    ((T815_Str *)s)->Assign(&DAT_00abf6b8,&DAT_00abf6be);
    o.v.b = 0;
    o.v.e = 0;
    o.v.c = 0;
    o.v.Assign(s[0],s[1],&loc_21);
    o.vt = &PTR_FUN_00a80810;
    o.x = 0;
    c2 = ((T815_Self *)arg1)->F812290(&o);
    if (o.v.b != 0)
    {
        RZSTLFree((void *)o.v.b);
    }
    if (c2 != '\0')
    {
        *(unsigned int *)(arg1 + 0x1c4) = 0x1fb;
        c2 = ((T815_Self *)arg1)->F813d30(&loc_20,loc_1c);
        if ((c2 == '\0') || (loc_20 != 2))
        {
            c2 = '\0';
        }
    }
    *(unsigned char *)(arg1 + 0xa15) = 0;
    *(unsigned int *)(arg1 + 0x1b8) = 2;
    *(unsigned int *)(arg1 + 0x1bc) = 100;
    *(unsigned int *)(arg1 + 0x1c4) = 500;
    if (*(int *)(arg1 + 0x28) != 0)
    {
        i4 = FUN_009133da(0x2c);
        pi5 = i4 ? ((T815_Msg *)i4)->Ctor() : (int *)0x0;
        if (pi5 != (int *)0x0)
        {
            VC0(pi5,1);
        }
        VC1(pi5,5,0x57386933);
        VC1(pi5,11,0);
        VC1(pi5,16,0);
        VC1(pi5,21,c2 != '\0');
        VC1(pi5,12,arg1);
        VC1(*(int **)(arg1 + 0x28),3,pi5);
        VC0(pi5,2);
    }
    return c2;
}
#pragma code_seg()








