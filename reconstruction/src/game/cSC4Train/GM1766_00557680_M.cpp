typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;
void __fastcall PlayerDriveCheckForDerail(int *arg1);

/* mac: cSC4TrafficEffectManager::CreateEffect (mac 000ce140, fp) */

struct V0 { virtual int s0(); virtual int s1(); virtual int s2(); virtual int s3(); virtual int s4(); virtual int s5(); virtual int s6(); virtual int s7(); virtual int s8(); virtual int s9(); virtual int s10(); virtual int s11(); virtual int s12(); virtual int s13(); virtual int s14(); virtual int s15(); virtual int s16(); virtual int s17(); virtual int s18(); virtual int s19(); virtual int s20(); virtual int s21(); virtual int s22(); virtual int s23(); virtual int s24(); virtual int s25(); virtual int s26(); virtual int s27(); virtual int s28(); virtual int s29(); virtual int s30(); virtual int s31(); virtual int s32(); virtual int s33(); virtual int s34(); virtual int s35(); virtual int s36(); virtual int s37(); virtual int s38(); virtual int s39(); virtual int s40(); virtual int s41(); virtual int s42(); virtual int s43(); virtual int s44(); virtual int s45(); virtual int s46(); virtual int s47(); virtual int s48(); virtual int s49(); virtual int s50(); virtual int s51(); virtual int s52(); virtual int s53(); virtual int s54(); virtual int s55(); virtual int s56(); virtual int s57(); virtual int s58(); virtual int s59(); virtual int s60(); virtual int s61(); virtual int s62(); virtual int s63(); virtual int s64(); virtual int s65(); virtual int s66(); virtual int s67(); virtual int s68(); virtual int s69(); virtual int s70(); virtual int s71(); virtual int s72(); virtual int s73(); virtual int s74(); virtual int s75(); virtual int s76(); virtual int s77(); virtual int s78(); virtual int s79(); virtual int s80(); virtual int s81(); virtual int s82(); virtual int s83(); virtual int s84(); virtual int s85(); virtual int s86(); virtual int s87(); virtual int s88(); virtual int s89(); virtual int s90(); virtual int s91(); virtual int s92(); virtual int s93(); virtual int s94(); virtual int s95(); virtual int s96(); virtual int s97(); virtual int s98(); virtual int s99(); virtual int s100(); virtual int s101(); virtual int s102(); virtual int s103(); virtual int s104(); virtual int s105(); virtual int s106(); virtual int s107(); virtual int s108(); virtual int s109(); virtual int s110(); virtual int s111(); virtual int s112(); virtual int s113(); virtual int s114(); virtual int s115(); virtual int s116(); virtual int s117(); virtual int s118(); virtual int s119(); virtual int s120(); virtual int s121(); virtual int s122(); virtual int s123(); virtual int s124(); virtual int s125(); virtual int s126(); virtual int s127(); };
struct V2 { virtual int s0(int,int); virtual int s1(int,int); virtual int s2(int,int); virtual int s3(int,int); virtual int s4(int,int); virtual int s5(int,int); virtual int s6(int,int); virtual int s7(int,int); virtual int s8(int,int); virtual int s9(int,int); virtual int s10(int,int); virtual int s11(int,int); virtual int s12(int,int); virtual int s13(int,int); virtual int s14(int,int); virtual int s15(int,int); virtual int s16(int,int); virtual int s17(int,int); virtual int s18(int,int); virtual int s19(int,int); virtual int s20(int,int); virtual int s21(int,int); virtual int s22(int,int); virtual int s23(int,int); virtual int s24(int,int); virtual int s25(int,int); virtual int s26(int,int); virtual int s27(int,int); virtual int s28(int,int); virtual int s29(int,int); virtual int s30(int,int); virtual int s31(int,int); virtual int s32(int,int); virtual int s33(int,int); virtual int s34(int,int); virtual int s35(int,int); virtual int s36(int,int); virtual int s37(int,int); virtual int s38(int,int); virtual int s39(int,int); virtual int s40(int,int); virtual int s41(int,int); virtual int s42(int,int); virtual int s43(int,int); virtual int s44(int,int); virtual int s45(int,int); virtual int s46(int,int); virtual int s47(int,int); virtual int s48(int,int); virtual int s49(int,int); virtual int s50(int,int); virtual int s51(int,int); virtual int s52(int,int); virtual int s53(int,int); virtual int s54(int,int); virtual int s55(int,int); virtual int s56(int,int); virtual int s57(int,int); virtual int s58(int,int); virtual int s59(int,int); virtual int s60(int,int); virtual int s61(int,int); virtual int s62(int,int); virtual int s63(int,int); virtual int s64(int,int); virtual int s65(int,int); virtual int s66(int,int); virtual int s67(int,int); virtual int s68(int,int); virtual int s69(int,int); virtual int s70(int,int); virtual int s71(int,int); virtual int s72(int,int); virtual int s73(int,int); virtual int s74(int,int); virtual int s75(int,int); virtual int s76(int,int); virtual int s77(int,int); virtual int s78(int,int); virtual int s79(int,int); virtual int s80(int,int); virtual int s81(int,int); virtual int s82(int,int); virtual int s83(int,int); virtual int s84(int,int); virtual int s85(int,int); virtual int s86(int,int); virtual int s87(int,int); virtual int s88(int,int); virtual int s89(int,int); virtual int s90(int,int); virtual int s91(int,int); virtual int s92(int,int); virtual int s93(int,int); virtual int s94(int,int); virtual int s95(int,int); virtual int s96(int,int); virtual int s97(int,int); virtual int s98(int,int); virtual int s99(int,int); virtual int s100(int,int); virtual int s101(int,int); virtual int s102(int,int); virtual int s103(int,int); virtual int s104(int,int); virtual int s105(int,int); virtual int s106(int,int); virtual int s107(int,int); virtual int s108(int,int); virtual int s109(int,int); virtual int s110(int,int); virtual int s111(int,int); virtual int s112(int,int); virtual int s113(int,int); virtual int s114(int,int); virtual int s115(int,int); virtual int s116(int,int); virtual int s117(int,int); virtual int s118(int,int); virtual int s119(int,int); virtual int s120(int,int); virtual int s121(int,int); virtual int s122(int,int); virtual int s123(int,int); virtual int s124(int,int); virtual int s125(int,int); virtual int s126(int,int); virtual int s127(int,int); };
#define VC0(o,n) ((V0*)(o))->s##n()
#define VC2(o,n,a0,a1) ((V2*)(o))->s##n((int)(a0),(int)(a1))

#include "cRZRandom.h"

extern cRZRandomSuper g_rand_00b21d78;
extern int DAT_00b22960_i;
struct KHParams { char unknown_0x00[0x4c]; float limit; };
struct KHTmpl { KHParams *GetParams(); };
struct KHObj { char unknown_0x00[0xc]; KHTmpl *tmpl; char unknown_0x10[0x54]; KHParams *params; };
struct Aems_3dc0 { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void Play(int); };
Aems_3dc0 *__cdecl Aems_602640();

struct TCar { char unknown_0x00[0x58]; float x, y, z; };
__forceinline float TDot(const TCar &a, const TCar &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
struct TMsg { float a, b, c; TMsg() : a(0.0f), b(0.0f), c(0.0f) {} };

__forceinline float TDot2(const TCar &a, const TCar &b) { return b.x * a.x + b.y * a.y + b.z * a.z; }
__forceinline float TDot3(const float *a, const float *b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
#pragma code_seg(".text$00557680")
void __fastcall PlayerDriveCheckForDerail(int *arg1)
{
    if ((char)arg1[0xbe] != '\0')
    {
        TCar **it = (TCar **)arg1[0xb4];
        TCar *car = 0;
        int i = 0;
        do
        {
            if (it == (TCar **)arg1[0xb5])
                break;
            car = *it;
            i++;
            it++;
        }
        while (i < 5);
        if (car != 0)
        {
            if (TDot3(&((TCar *)arg1)->x, &car->x) < 0.05f &&
                g_rand_00b21d78.RandomDoubleUniform() < 0.1f)
            {
                TMsg m;
                VC2(arg1,65,arg1,&m);
                VC2(arg1,30,0x8000000,1);
                VC2(arg1,102,0xb,1);
            }
            if (*(float *)&arg1[0xbd] != 0.0f)
            {
                KHObj *o = (KHObj *)VC0(arg1,67);
                if (o != 0)
                {
                    KHParams *p;
                    if (o->params)
                        p = o->params;
                    else
                    {
                        if (o->tmpl == 0)
                            return;
                        p = o->tmpl->GetParams();
                    }
                    if (p != 0 && *(float *)&arg1[0xbd] > p->limit)
                    {
                        Aems_602640()->Play(DAT_00b22960_i);
                        TMsg m;
                                VC2(arg1,65,arg1,&m);
                        VC2(arg1,30,0x8000000,1);
                        VC2(arg1,102,0xb,1);
                    }
                }
            }
        }
    }
}
#pragma code_seg()







