typedef unsigned bool undefined;
typedef int code(...);
 typedef unsigned short wchar_t;
void __fastcall ShutdownApplicationServices(int arg1);
extern undefined DAT_00b43cf8;
extern undefined DAT_00b43d1c;
extern undefined DAT_00b43dd0;
extern undefined DAT_00b43dd8;
extern undefined DAT_00b43ddc;


struct V0 { virtual int s0(); virtual int s1(); virtual int s2(); virtual int s3(); virtual int s4(); virtual int s5(); virtual int s6(); virtual int s7(); virtual int s8(); virtual int s9(); virtual int s10(); virtual int s11(); virtual int s12(); virtual int s13(); virtual int s14(); virtual int s15(); virtual int s16(); virtual int s17(); virtual int s18(); virtual int s19(); virtual int s20(); virtual int s21(); virtual int s22(); virtual int s23(); virtual int s24(); virtual int s25(); virtual int s26(); virtual int s27(); virtual int s28(); virtual int s29(); virtual int s30(); virtual int s31(); virtual int s32(); virtual int s33(); virtual int s34(); virtual int s35(); virtual int s36(); virtual int s37(); virtual int s38(); virtual int s39(); virtual int s40(); virtual int s41(); virtual int s42(); virtual int s43(); virtual int s44(); virtual int s45(); virtual int s46(); virtual int s47(); virtual int s48(); virtual int s49(); virtual int s50(); virtual int s51(); virtual int s52(); virtual int s53(); virtual int s54(); virtual int s55(); virtual int s56(); virtual int s57(); virtual int s58(); virtual int s59(); virtual int s60(); virtual int s61(); virtual int s62(); virtual int s63(); virtual int s64(); virtual int s65(); virtual int s66(); virtual int s67(); virtual int s68(); virtual int s69(); virtual int s70(); virtual int s71(); virtual int s72(); virtual int s73(); virtual int s74(); virtual int s75(); virtual int s76(); virtual int s77(); virtual int s78(); virtual int s79(); virtual int s80(); virtual int s81(); virtual int s82(); virtual int s83(); virtual int s84(); virtual int s85(); virtual int s86(); virtual int s87(); virtual int s88(); virtual int s89(); virtual int s90(); virtual int s91(); virtual int s92(); virtual int s93(); virtual int s94(); virtual int s95(); virtual int s96(); virtual int s97(); virtual int s98(); virtual int s99(); virtual int s100(); virtual int s101(); virtual int s102(); virtual int s103(); virtual int s104(); virtual int s105(); virtual int s106(); virtual int s107(); virtual int s108(); virtual int s109(); virtual int s110(); virtual int s111(); virtual int s112(); virtual int s113(); virtual int s114(); virtual int s115(); virtual int s116(); virtual int s117(); virtual int s118(); virtual int s119(); virtual int s120(); virtual int s121(); virtual int s122(); virtual int s123(); virtual int s124(); virtual int s125(); virtual int s126(); virtual int s127(); };
#define VC0(o,n) ((V0*)(o))->s##n()

struct G7_Cam { void Shutdown(); };
struct G7_Dll { bool OnUnload(); };
#pragma code_seg(".text$007AC380")
void __fastcall ShutdownApplicationServices(int arg1)
{
    int *pi1;
    DAT_00b43d1c = 0;
    if (*(int **)(arg1 + 0x15c) != (int *)0x0)
    {
        VC0(*(int **)(arg1 + 0x15c),4);
        pi1 = *(int **)(arg1 + 0x15c);
        if (pi1 != (int *)0x0)
        {
            *(unsigned int *)(arg1 + 0x15c) = 0;
            VC0(pi1,2);
        }
    }
    DAT_00b43ddc = 0;
    DAT_00b43dd8 = 0;
    DAT_00b43dd0 = 0;
    if (*(int **)(arg1 + 0x168) != (int *)0x0)
    {
        VC0(*(int **)(arg1 + 0x168),4);
        pi1 = *(int **)(arg1 + 0x168);
        if (pi1 != (int *)0x0)
        {
            *(unsigned int *)(arg1 + 0x168) = 0;
            VC0(pi1,2);
        }
    }
    if (0 != *(G7_Cam **)(arg1 + 0x164))
    {
        (*(G7_Cam **)(arg1 + 0x164))->Shutdown();
        pi1 = *(int **)(arg1 + 0x164);
        if (pi1 != (int *)0x0)
        {
            *(unsigned int *)(arg1 + 0x164) = 0;
            VC0(pi1,2);
        }
    }
    if (*(G7_Dll **)(arg1 + 0x160) != 0)
    {
        (*(G7_Dll **)(arg1 + 0x160))->OnUnload();
        pi1 = *(int **)(arg1 + 0x160);
        if (pi1 != (int *)0x0)
        {
            *(unsigned int *)(arg1 + 0x160) = 0;
            VC0(pi1,2);
        }
    }
    DAT_00b43cf8 = 0;
    if (*(int **)(arg1 + 0x16c) != (int *)0x0)
    {
        VC0(*(int **)(arg1 + 0x16c),4);
        pi1 = *(int **)(arg1 + 0x16c);
        if (pi1 != (int *)0x0)
        {
            *(unsigned int *)(arg1 + 0x16c) = 0;
            VC0(pi1,2);
        }
    }
    if (*(int **)(arg1 + 0x158) != (int *)0x0)
    {
        VC0(*(int **)(arg1 + 0x158),4);
        pi1 = *(int **)(arg1 + 0x158);
        if (pi1 != (int *)0x0)
        {
            *(unsigned int *)(arg1 + 0x158) = 0;
            VC0(pi1,2);
        }
    }
}
#pragma code_seg()




