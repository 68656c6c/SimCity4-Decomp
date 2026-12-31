typedef unsigned int uint;
typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;
void __fastcall FUN_0062caf0(unsigned int *arg1);
uint FUN_00626d30(...);
uint FUN_0062c590(...);
void RZSTLFree(void *block);
extern unsigned char PTR_FUN_00aa8738;
extern unsigned char PTR_FUN_00aa8748;

/* mac: cSC4NetworkTool::InsertTunnelPieces (mac 00128aee, const) */

struct V0 { virtual int s0(); virtual int s1(); virtual int s2(); virtual int s3(); virtual int s4(); virtual int s5(); virtual int s6(); virtual int s7(); virtual int s8(); virtual int s9(); virtual int s10(); virtual int s11(); virtual int s12(); virtual int s13(); virtual int s14(); virtual int s15(); virtual int s16(); virtual int s17(); virtual int s18(); virtual int s19(); virtual int s20(); virtual int s21(); virtual int s22(); virtual int s23(); virtual int s24(); virtual int s25(); virtual int s26(); virtual int s27(); virtual int s28(); virtual int s29(); virtual int s30(); virtual int s31(); virtual int s32(); virtual int s33(); virtual int s34(); virtual int s35(); virtual int s36(); virtual int s37(); virtual int s38(); virtual int s39(); virtual int s40(); virtual int s41(); virtual int s42(); virtual int s43(); virtual int s44(); virtual int s45(); virtual int s46(); virtual int s47(); virtual int s48(); virtual int s49(); virtual int s50(); virtual int s51(); virtual int s52(); virtual int s53(); virtual int s54(); virtual int s55(); virtual int s56(); virtual int s57(); virtual int s58(); virtual int s59(); virtual int s60(); virtual int s61(); virtual int s62(); virtual int s63(); virtual int s64(); virtual int s65(); virtual int s66(); virtual int s67(); virtual int s68(); virtual int s69(); virtual int s70(); virtual int s71(); virtual int s72(); virtual int s73(); virtual int s74(); virtual int s75(); virtual int s76(); virtual int s77(); virtual int s78(); virtual int s79(); virtual int s80(); virtual int s81(); virtual int s82(); virtual int s83(); virtual int s84(); virtual int s85(); virtual int s86(); virtual int s87(); virtual int s88(); virtual int s89(); virtual int s90(); virtual int s91(); virtual int s92(); virtual int s93(); virtual int s94(); virtual int s95(); virtual int s96(); virtual int s97(); virtual int s98(); virtual int s99(); virtual int s100(); virtual int s101(); virtual int s102(); virtual int s103(); virtual int s104(); virtual int s105(); virtual int s106(); virtual int s107(); virtual int s108(); virtual int s109(); virtual int s110(); virtual int s111(); virtual int s112(); virtual int s113(); virtual int s114(); virtual int s115(); virtual int s116(); virtual int s117(); virtual int s118(); virtual int s119(); virtual int s120(); virtual int s121(); virtual int s122(); virtual int s123(); virtual int s124(); virtual int s125(); virtual int s126(); virtual int s127(); };
#define VC0(o,n) ((V0*)(o))->s##n()

struct H62 { void f624f70(); void f4676a0(int); void f6602c0(); void f62be40(); void f8eba60(); void f647ae0(); };
#define H62_AT(o) ((H62 *)((char *)arg1 + (o)))
#pragma code_seg(".text$0062CAF0")
void __fastcall FUN_0062caf0(unsigned int *arg1)
{
    int *pi1;
    char tmpc;
    *arg1 = (unsigned int)(&PTR_FUN_00aa8748);
    arg1[1] = (unsigned int)(&PTR_FUN_00aa8738);
    FUN_00626d30();
    if (arg1[0xd2] != 0)
    {
        RZSTLFree((void *)arg1[0xd2]);
    }
    if (arg1[0xcf] != 0)
    {
        RZSTLFree((void *)arg1[0xcf]);
    }
    H62_AT(0x290)->f624f70();
    pi1 = (int *)(arg1 + 0x8a);
    if (pi1[1] != 0)
    {
        ((H62 *)pi1)->f4676a0(*(int *)(*pi1 + 4));
        *(int *)(*pi1 + 8) = *pi1;
        *(int *)(*pi1 + 4) = 0;
        *(int *)(*pi1 + 0xc) = *pi1;
        pi1[1] = 0;
    }
    if (*pi1 != 0)
    {
        RZSTLFree((void *)*pi1);
    }
    pi1 = (int *)(arg1 + 0x85);
    if (pi1[1] != 0)
    {
        ((H62 *)pi1)->f4676a0(*(int *)(*pi1 + 4));
        *(int *)(*pi1 + 8) = *pi1;
        *(int *)(*pi1 + 4) = 0;
        *(int *)(*pi1 + 0xc) = *pi1;
        pi1[1] = 0;
    }
    if (*pi1 != 0)
    {
        RZSTLFree((void *)*pi1);
    }
    if (arg1[0x7d] != 0)
    {
        RZSTLFree((void *)arg1[0x7d]);
    }
    if ((int *)arg1[0x7c] != (int *)0x0)
    {
        VC0((int *)arg1[0x7c],2);
    }
    H62_AT(0x188)->f6602c0();
    H62_AT(0x124)->f6602c0();
    if (arg1[0x46] != 0)
    {
        RZSTLFree((void *)arg1[0x46]);
    }
    if (arg1[0x43] != 0)
    {
        RZSTLFree((void *)arg1[0x43]);
    }
    if (arg1[0x40] != 0)
    {
        RZSTLFree((void *)arg1[0x40]);
    }
    if (arg1[0x3c] != 0)
    {
        RZSTLFree((void *)arg1[0x3c]);
    }
    if (arg1[0x39] != 0)
    {
        RZSTLFree((void *)arg1[0x39]);
    }
    FUN_0062c590(arg1[0x36],arg1[0x37],&tmpc);
    if (arg1[0x36] != 0)
    {
        RZSTLFree((void *)arg1[0x36]);
    }
    H62_AT(0xcc)->f62be40();
    {
        int *q = (int *)((char *)arg1 + 0xb8);
        ((H62 *)q)->f8eba60();
        if (q[1] != 0)
        {
            RZSTLFree((void *)q[1]);
        }
    }
    {
        int *q = (int *)((char *)arg1 + 0xa4);
        ((H62 *)q)->f8eba60();
        if (q[1] != 0)
        {
            RZSTLFree((void *)q[1]);
        }
    }
    if (arg1[0x26] != 0)
    {
        RZSTLFree((void *)arg1[0x26]);
    }
    {
        int *q = (int *)((char *)arg1 + 0x84);
        ((H62 *)q)->f8eba60();
        if (q[1] != 0)
        {
            RZSTLFree((void *)q[1]);
        }
    }
    if (arg1[0x18] != 0)
    {
        RZSTLFree((void *)arg1[0x18]);
    }
    if (arg1[0x15] != 0)
    {
        RZSTLFree((void *)arg1[0x15]);
    }
    H62_AT(0x1c)->f647ae0();
    if (arg1[2] != 0)
    {
        RZSTLFree((void *)arg1[2]);
    }
    return;
}
#pragma code_seg()










