typedef unsigned int uint; typedef unsigned short ushort;
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long ulonglong_0061A850; typedef long long longlong;
typedef unsigned char uchar; typedef signed char sbyte_0061A850;
typedef int code(...);
 typedef unsigned short wchar_t;
#define swi(x) ((code*)0)
#define SQRT(x) (x)
#define ROUND(x) ((longlong)(x))
#define NAN(x) ((x)!=(x))
#define LOCK() do{}while(0)
#define UNLOCK() do{}while(0)
#define in(x) 0
#define out(x,y) do{}while(0)
#define SUB11(x,o) ((uchar)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT11(x) ((uchar)(x))
#define SEXT11(x) ((sbyte_0061A850)(x))
#define SUB12(x,o) ((ushort)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT12(x) ((ushort)(x))
#define SEXT12(x) ((short)(x))
#define SUB13(x,o) ((uint)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT13(x) ((uint)(x))
#define SEXT13(x) ((int)(x))
#define SUB14(x,o) ((uint)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT14(x) ((uint)(x))
#define SEXT14(x) ((int)(x))
#define SUB15(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT15(x) ((ulonglong_0061A850)(x))
#define SEXT15(x) ((longlong)(x))
#define SUB16(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT16(x) ((ulonglong_0061A850)(x))
#define SEXT16(x) ((longlong)(x))
#define SUB17(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT17(x) ((ulonglong_0061A850)(x))
#define SEXT17(x) ((longlong)(x))
#define SUB18(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT18(x) ((ulonglong_0061A850)(x))
#define SEXT18(x) ((longlong)(x))
#define CARRY1(a,b) ((uchar)((a)+(b))<(uchar)(a))
#define SCARRY1(a,b) (0)
#define SBORROW1(a,b) (0)
#define POPCOUNT(x) (0)
#define SUB21(x,o) ((uchar)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT21(x) ((uchar)(x))
#define SEXT21(x) ((sbyte_0061A850)(x))
#define SUB22(x,o) ((ushort)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT22(x) ((ushort)(x))
#define SEXT22(x) ((short)(x))
#define SUB23(x,o) ((uint)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT23(x) ((uint)(x))
#define SEXT23(x) ((int)(x))
#define SUB24(x,o) ((uint)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT24(x) ((uint)(x))
#define SEXT24(x) ((int)(x))
#define SUB25(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT25(x) ((ulonglong_0061A850)(x))
#define SEXT25(x) ((longlong)(x))
#define SUB26(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT26(x) ((ulonglong_0061A850)(x))
#define SEXT26(x) ((longlong)(x))
#define SUB27(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT27(x) ((ulonglong_0061A850)(x))
#define SEXT27(x) ((longlong)(x))
#define SUB28(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT28(x) ((ulonglong_0061A850)(x))
#define SEXT28(x) ((longlong)(x))
#define CARRY2(a,b) ((ushort)((a)+(b))<(ushort)(a))
#define SCARRY2(a,b) (0)
#define SBORROW2(a,b) (0)
#define POPCOUNT(x) (0)
#define SUB31(x,o) ((uchar)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT31(x) ((uchar)(x))
#define SEXT31(x) ((sbyte_0061A850)(x))
#define SUB32(x,o) ((ushort)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT32(x) ((ushort)(x))
#define SEXT32(x) ((short)(x))
#define SUB33(x,o) ((uint)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT33(x) ((uint)(x))
#define SEXT33(x) ((int)(x))
#define SUB34(x,o) ((uint)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT34(x) ((uint)(x))
#define SEXT34(x) ((int)(x))
#define SUB35(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT35(x) ((ulonglong_0061A850)(x))
#define SEXT35(x) ((longlong)(x))
#define SUB36(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT36(x) ((ulonglong_0061A850)(x))
#define SEXT36(x) ((longlong)(x))
#define SUB37(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT37(x) ((ulonglong_0061A850)(x))
#define SEXT37(x) ((longlong)(x))
#define SUB38(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT38(x) ((ulonglong_0061A850)(x))
#define SEXT38(x) ((longlong)(x))
#define CARRY3(a,b) ((uint)((a)+(b))<(uint)(a))
#define SCARRY3(a,b) (0)
#define SBORROW3(a,b) (0)
#define POPCOUNT(x) (0)
#define SUB41(x,o) ((uchar)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT41(x) ((uchar)(x))
#define SEXT41(x) ((sbyte_0061A850)(x))
#define SUB42(x,o) ((ushort)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT42(x) ((ushort)(x))
#define SEXT42(x) ((short)(x))
#define SUB43(x,o) ((uint)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT43(x) ((uint)(x))
#define SEXT43(x) ((int)(x))
#define SUB44(x,o) ((uint)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT44(x) ((uint)(x))
#define SEXT44(x) ((int)(x))
#define SUB45(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT45(x) ((ulonglong_0061A850)(x))
#define SEXT45(x) ((longlong)(x))
#define SUB46(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT46(x) ((ulonglong_0061A850)(x))
#define SEXT46(x) ((longlong)(x))
#define SUB47(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT47(x) ((ulonglong_0061A850)(x))
#define SEXT47(x) ((longlong)(x))
#define SUB48(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT48(x) ((ulonglong_0061A850)(x))
#define SEXT48(x) ((longlong)(x))
#define CARRY4(a,b) ((uint)((a)+(b))<(uint)(a))
#define SCARRY4(a,b) (0)
#define SBORROW4(a,b) (0)
#define POPCOUNT(x) (0)
#define SUB51(x,o) ((uchar)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT51(x) ((uchar)(x))
#define SEXT51(x) ((sbyte_0061A850)(x))
#define SUB52(x,o) ((ushort)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT52(x) ((ushort)(x))
#define SEXT52(x) ((short)(x))
#define SUB53(x,o) ((uint)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT53(x) ((uint)(x))
#define SEXT53(x) ((int)(x))
#define SUB54(x,o) ((uint)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT54(x) ((uint)(x))
#define SEXT54(x) ((int)(x))
#define SUB55(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT55(x) ((ulonglong_0061A850)(x))
#define SEXT55(x) ((longlong)(x))
#define SUB56(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT56(x) ((ulonglong_0061A850)(x))
#define SEXT56(x) ((longlong)(x))
#define SUB57(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT57(x) ((ulonglong_0061A850)(x))
#define SEXT57(x) ((longlong)(x))
#define SUB58(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT58(x) ((ulonglong_0061A850)(x))
#define SEXT58(x) ((longlong)(x))
#define CARRY5(a,b) ((ulonglong_0061A850)((a)+(b))<(ulonglong_0061A850)(a))
#define SCARRY5(a,b) (0)
#define SBORROW5(a,b) (0)
#define POPCOUNT(x) (0)
#define SUB61(x,o) ((uchar)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT61(x) ((uchar)(x))
#define SEXT61(x) ((sbyte_0061A850)(x))
#define SUB62(x,o) ((ushort)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT62(x) ((ushort)(x))
#define SEXT62(x) ((short)(x))
#define SUB63(x,o) ((uint)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT63(x) ((uint)(x))
#define SEXT63(x) ((int)(x))
#define SUB64(x,o) ((uint)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT64(x) ((uint)(x))
#define SEXT64(x) ((int)(x))
#define SUB65(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT65(x) ((ulonglong_0061A850)(x))
#define SEXT65(x) ((longlong)(x))
#define SUB66(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT66(x) ((ulonglong_0061A850)(x))
#define SEXT66(x) ((longlong)(x))
#define SUB67(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT67(x) ((ulonglong_0061A850)(x))
#define SEXT67(x) ((longlong)(x))
#define SUB68(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT68(x) ((ulonglong_0061A850)(x))
#define SEXT68(x) ((longlong)(x))
#define CARRY6(a,b) ((ulonglong_0061A850)((a)+(b))<(ulonglong_0061A850)(a))
#define SCARRY6(a,b) (0)
#define SBORROW6(a,b) (0)
#define POPCOUNT(x) (0)
#define SUB71(x,o) ((uchar)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT71(x) ((uchar)(x))
#define SEXT71(x) ((sbyte_0061A850)(x))
#define SUB72(x,o) ((ushort)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT72(x) ((ushort)(x))
#define SEXT72(x) ((short)(x))
#define SUB73(x,o) ((uint)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT73(x) ((uint)(x))
#define SEXT73(x) ((int)(x))
#define SUB74(x,o) ((uint)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT74(x) ((uint)(x))
#define SEXT74(x) ((int)(x))
#define SUB75(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT75(x) ((ulonglong_0061A850)(x))
#define SEXT75(x) ((longlong)(x))
#define SUB76(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT76(x) ((ulonglong_0061A850)(x))
#define SEXT76(x) ((longlong)(x))
#define SUB77(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT77(x) ((ulonglong_0061A850)(x))
#define SEXT77(x) ((longlong)(x))
#define SUB78(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT78(x) ((ulonglong_0061A850)(x))
#define SEXT78(x) ((longlong)(x))
#define CARRY7(a,b) ((ulonglong_0061A850)((a)+(b))<(ulonglong_0061A850)(a))
#define SCARRY7(a,b) (0)
#define SBORROW7(a,b) (0)
#define POPCOUNT(x) (0)
#define SUB81(x,o) ((uchar)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT81(x) ((uchar)(x))
#define SEXT81(x) ((sbyte_0061A850)(x))
#define SUB82(x,o) ((ushort)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT82(x) ((ushort)(x))
#define SEXT82(x) ((short)(x))
#define SUB83(x,o) ((uint)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT83(x) ((uint)(x))
#define SEXT83(x) ((int)(x))
#define SUB84(x,o) ((uint)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT84(x) ((uint)(x))
#define SEXT84(x) ((int)(x))
#define SUB85(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT85(x) ((ulonglong_0061A850)(x))
#define SEXT85(x) ((longlong)(x))
#define SUB86(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT86(x) ((ulonglong_0061A850)(x))
#define SEXT86(x) ((longlong)(x))
#define SUB87(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT87(x) ((ulonglong_0061A850)(x))
#define SEXT87(x) ((longlong)(x))
#define SUB88(x,o) ((ulonglong_0061A850)((ulonglong_0061A850)(x)>>(8*(o))))
#define ZEXT88(x) ((ulonglong_0061A850)(x))
#define SEXT88(x) ((longlong)(x))
#define CARRY8(a,b) ((ulonglong_0061A850)((a)+(b))<(ulonglong_0061A850)(a))
#define SCARRY8(a,b) (0)
#define SBORROW8(a,b) (0)
#define POPCOUNT(x) (0)
uint __fastcall FUN_007d2970_0061A850(int,int,int,int,int);
uint __fastcall FUN_007d2990_0061A850(int,int,int,int,int,int);
uint __fastcall FUN_007d29f0_0061A850(int,int,int,int,int);
uint __fastcall FUN_007d2d20_0061A850(int);
uint __fastcall FUN_007d31b0_0061A850(int,int,int);
uint __fastcall FUN_007d3290_0061A850(int);
uint __fastcall FUN_007d4070_0061A850(int,int,int,int);
uint __fastcall FUN_007d41e0_0061A850(int,int,int,int,int);
uint __fastcall FUN_007d4280_0061A850(int,int,int,int,int);
uint __fastcall FUN_007d4530_0061A850(int,int,int);
extern undefined DAT_00aa7d28_0061A850;
extern undefined DAT_00aa7d34_0061A850;
extern undefined DAT_00b0b374_0061A850;
extern undefined DAT_00b0b388_0061A850;
extern undefined DAT_00b43cf4_0061A850;
extern undefined DAT_00b45268_0061A850;
extern undefined DAT_00b45270_0061A850;


struct V0_0061A850 { virtual int s0_0061A850(); virtual int s1(); virtual int s2(); virtual int s3_0061A850(); virtual int s4_0061A850(); virtual int s5_0061A850(); virtual int s6_0061A850(); virtual int s7_0061A850(); virtual int s8_0061A850(); virtual int s9_0061A850(); virtual int s10_0061A850(); virtual int s11_0061A850(); virtual int s12_0061A850(); virtual int s13_0061A850(); virtual int s14_0061A850(); virtual int s15_0061A850(); virtual int s16_0061A850(); virtual int s17_0061A850(); virtual int s18_0061A850(); virtual int s19_0061A850(); virtual int s20_0061A850(); virtual int s21_0061A850(); virtual int s22_0061A850(); virtual int s23_0061A850(); virtual int s24_0061A850(); virtual int s25_0061A850(); virtual int s26_0061A850(); virtual int s27_0061A850(); virtual int s28_0061A850(); virtual int s29_0061A850(); virtual int s30_0061A850(); virtual int s31_0061A850(); virtual int s32_0061A850(); virtual int s33_0061A850(); virtual int s34_0061A850(); virtual int s35_0061A850(); virtual int s36_0061A850(); virtual int s37_0061A850(); virtual int s38_0061A850(); virtual int s39_0061A850(); virtual int s40_0061A850(); virtual int s41_0061A850(); virtual int s42_0061A850(); virtual int s43_0061A850(); virtual int s44_0061A850(); virtual int s45_0061A850(); virtual int s46_0061A850(); virtual int s47_0061A850(); virtual int s48_0061A850(); virtual int s49_0061A850(); virtual int s50_0061A850(); virtual int s51_0061A850(); virtual int s52_0061A850(); virtual int s53_0061A850(); virtual int s54_0061A850(); virtual int s55_0061A850(); virtual int s56_0061A850(); virtual int s57_0061A850(); virtual int s58_0061A850(); virtual int s59_0061A850(); virtual int s60_0061A850(); virtual int s61_0061A850(); virtual int s62_0061A850(); virtual int s63_0061A850(); virtual int s64_0061A850(); virtual int s65_0061A850(); virtual int s66_0061A850(); virtual int s67_0061A850(); virtual int s68_0061A850(); virtual int s69_0061A850(); virtual int s70_0061A850(); virtual int s71_0061A850(); virtual int s72_0061A850(); virtual int s73_0061A850(); virtual int s74_0061A850(); virtual int s75_0061A850(); virtual int s76_0061A850(); virtual int s77_0061A850(); virtual int s78_0061A850(); virtual int s79_0061A850(); virtual int s80_0061A850(); virtual int s81_0061A850(); virtual int s82_0061A850(); virtual int s83_0061A850(); virtual int s84_0061A850(); virtual int s85_0061A850(); virtual int s86_0061A850(); virtual int s87_0061A850(); virtual int s88_0061A850(); virtual int s89_0061A850(); virtual int s90_0061A850(); virtual int s91_0061A850(); virtual int s92_0061A850(); virtual int s93_0061A850(); virtual int s94_0061A850(); virtual int s95_0061A850(); virtual int s96_0061A850(); virtual int s97_0061A850(); virtual int s98_0061A850(); virtual int s99_0061A850(); virtual int s100_0061A850(); virtual int s101_0061A850(); virtual int s102_0061A850(); virtual int s103_0061A850(); virtual int s104_0061A850(); virtual int s105_0061A850(); virtual int s106_0061A850(); virtual int s107_0061A850(); virtual int s108_0061A850(); virtual int s109_0061A850(); virtual int s110_0061A850(); virtual int s111_0061A850(); virtual int s112_0061A850(); virtual int s113_0061A850(); virtual int s114_0061A850(); virtual int s115_0061A850(); virtual int s116_0061A850(); virtual int s117_0061A850(); virtual int s118_0061A850(); virtual int s119_0061A850(); virtual int s120_0061A850(); virtual int s121_0061A850(); virtual int s122_0061A850(); virtual int s123_0061A850(); virtual int s124_0061A850(); virtual int s125_0061A850(); virtual int s126_0061A850(); virtual int s127_0061A850(); };
struct V1_0061A850 { virtual int s0_0061A850(int); virtual int s1(int); virtual int s2(int); virtual int s3_0061A850(int); virtual int s4_0061A850(int); virtual int s5_0061A850(int); virtual int s6_0061A850(int); virtual int s7_0061A850(int); virtual int s8_0061A850(int); virtual int s9_0061A850(int); virtual int s10_0061A850(int); virtual int s11_0061A850(int); virtual int s12_0061A850(int); virtual int s13_0061A850(int); virtual int s14_0061A850(int); virtual int s15_0061A850(int); virtual int s16_0061A850(int); virtual int s17_0061A850(int); virtual int s18_0061A850(int); virtual int s19_0061A850(int); virtual int s20_0061A850(int); virtual int s21_0061A850(int); virtual int s22_0061A850(int); virtual int s23_0061A850(int); virtual int s24_0061A850(int); virtual int s25_0061A850(int); virtual int s26_0061A850(int); virtual int s27_0061A850(int); virtual int s28_0061A850(int); virtual int s29_0061A850(int); virtual int s30_0061A850(int); virtual int s31_0061A850(int); virtual int s32_0061A850(int); virtual int s33_0061A850(int); virtual int s34_0061A850(int); virtual int s35_0061A850(int); virtual int s36_0061A850(int); virtual int s37_0061A850(int); virtual int s38_0061A850(int); virtual int s39_0061A850(int); virtual int s40_0061A850(int); virtual int s41_0061A850(int); virtual int s42_0061A850(int); virtual int s43_0061A850(int); virtual int s44_0061A850(int); virtual int s45_0061A850(int); virtual int s46_0061A850(int); virtual int s47_0061A850(int); virtual int s48_0061A850(int); virtual int s49_0061A850(int); virtual int s50_0061A850(int); virtual int s51_0061A850(int); virtual int s52_0061A850(int); virtual int s53_0061A850(int); virtual int s54_0061A850(int); virtual int s55_0061A850(int); virtual int s56_0061A850(int); virtual int s57_0061A850(int); virtual int s58_0061A850(int); virtual int s59_0061A850(int); virtual int s60_0061A850(int); virtual int s61_0061A850(int); virtual int s62_0061A850(int); virtual int s63_0061A850(int); virtual int s64_0061A850(int); virtual int s65_0061A850(int); virtual int s66_0061A850(int); virtual int s67_0061A850(int); virtual int s68_0061A850(int); virtual int s69_0061A850(int); virtual int s70_0061A850(int); virtual int s71_0061A850(int); virtual int s72_0061A850(int); virtual int s73_0061A850(int); virtual int s74_0061A850(int); virtual int s75_0061A850(int); virtual int s76_0061A850(int); virtual int s77_0061A850(int); virtual int s78_0061A850(int); virtual int s79_0061A850(int); virtual int s80_0061A850(int); virtual int s81_0061A850(int); virtual int s82_0061A850(int); virtual int s83_0061A850(int); virtual int s84_0061A850(int); virtual int s85_0061A850(int); virtual int s86_0061A850(int); virtual int s87_0061A850(int); virtual int s88_0061A850(int); virtual int s89_0061A850(int); virtual int s90_0061A850(int); virtual int s91_0061A850(int); virtual int s92_0061A850(int); virtual int s93_0061A850(int); virtual int s94_0061A850(int); virtual int s95_0061A850(int); virtual int s96_0061A850(int); virtual int s97_0061A850(int); virtual int s98_0061A850(int); virtual int s99_0061A850(int); virtual int s100_0061A850(int); virtual int s101_0061A850(int); virtual int s102_0061A850(int); virtual int s103_0061A850(int); virtual int s104_0061A850(int); virtual int s105_0061A850(int); virtual int s106_0061A850(int); virtual int s107_0061A850(int); virtual int s108_0061A850(int); virtual int s109_0061A850(int); virtual int s110_0061A850(int); virtual int s111_0061A850(int); virtual int s112_0061A850(int); virtual int s113_0061A850(int); virtual int s114_0061A850(int); virtual int s115_0061A850(int); virtual int s116_0061A850(int); virtual int s117_0061A850(int); virtual int s118_0061A850(int); virtual int s119_0061A850(int); virtual int s120_0061A850(int); virtual int s121_0061A850(int); virtual int s122_0061A850(int); virtual int s123_0061A850(int); virtual int s124_0061A850(int); virtual int s125_0061A850(int); virtual int s126_0061A850(int); virtual int s127_0061A850(int); };
struct V2_0061A850 { virtual int s0_0061A850(int,int); virtual int s1(int,int); virtual int s2(int,int); virtual int s3_0061A850(int,int); virtual int s4_0061A850(int,int); virtual int s5_0061A850(int,int); virtual int s6_0061A850(int,int); virtual int s7_0061A850(int,int); virtual int s8_0061A850(int,int); virtual int s9_0061A850(int,int); virtual int s10_0061A850(int,int); virtual int s11_0061A850(int,int); virtual int s12_0061A850(int,int); virtual int s13_0061A850(int,int); virtual int s14_0061A850(int,int); virtual int s15_0061A850(int,int); virtual int s16_0061A850(int,int); virtual int s17_0061A850(int,int); virtual int s18_0061A850(int,int); virtual int s19_0061A850(int,int); virtual int s20_0061A850(int,int); virtual int s21_0061A850(int,int); virtual int s22_0061A850(int,int); virtual int s23_0061A850(int,int); virtual int s24_0061A850(int,int); virtual int s25_0061A850(int,int); virtual int s26_0061A850(int,int); virtual int s27_0061A850(int,int); virtual int s28_0061A850(int,int); virtual int s29_0061A850(int,int); virtual int s30_0061A850(int,int); virtual int s31_0061A850(int,int); virtual int s32_0061A850(int,int); virtual int s33_0061A850(int,int); virtual int s34_0061A850(int,int); virtual int s35_0061A850(int,int); virtual int s36_0061A850(int,int); virtual int s37_0061A850(int,int); virtual int s38_0061A850(int,int); virtual int s39_0061A850(int,int); virtual int s40_0061A850(int,int); virtual int s41_0061A850(int,int); virtual int s42_0061A850(int,int); virtual int s43_0061A850(int,int); virtual int s44_0061A850(int,int); virtual int s45_0061A850(int,int); virtual int s46_0061A850(int,int); virtual int s47_0061A850(int,int); virtual int s48_0061A850(int,int); virtual int s49_0061A850(int,int); virtual int s50_0061A850(int,int); virtual int s51_0061A850(int,int); virtual int s52_0061A850(int,int); virtual int s53_0061A850(int,int); virtual int s54_0061A850(int,int); virtual int s55_0061A850(int,int); virtual int s56_0061A850(int,int); virtual int s57_0061A850(int,int); virtual int s58_0061A850(int,int); virtual int s59_0061A850(int,int); virtual int s60_0061A850(int,int); virtual int s61_0061A850(int,int); virtual int s62_0061A850(int,int); virtual int s63_0061A850(int,int); virtual int s64_0061A850(int,int); virtual int s65_0061A850(int,int); virtual int s66_0061A850(int,int); virtual int s67_0061A850(int,int); virtual int s68_0061A850(int,int); virtual int s69_0061A850(int,int); virtual int s70_0061A850(int,int); virtual int s71_0061A850(int,int); virtual int s72_0061A850(int,int); virtual int s73_0061A850(int,int); virtual int s74_0061A850(int,int); virtual int s75_0061A850(int,int); virtual int s76_0061A850(int,int); virtual int s77_0061A850(int,int); virtual int s78_0061A850(int,int); virtual int s79_0061A850(int,int); virtual int s80_0061A850(int,int); virtual int s81_0061A850(int,int); virtual int s82_0061A850(int,int); virtual int s83_0061A850(int,int); virtual int s84_0061A850(int,int); virtual int s85_0061A850(int,int); virtual int s86_0061A850(int,int); virtual int s87_0061A850(int,int); virtual int s88_0061A850(int,int); virtual int s89_0061A850(int,int); virtual int s90_0061A850(int,int); virtual int s91_0061A850(int,int); virtual int s92_0061A850(int,int); virtual int s93_0061A850(int,int); virtual int s94_0061A850(int,int); virtual int s95_0061A850(int,int); virtual int s96_0061A850(int,int); virtual int s97_0061A850(int,int); virtual int s98_0061A850(int,int); virtual int s99_0061A850(int,int); virtual int s100_0061A850(int,int); virtual int s101_0061A850(int,int); virtual int s102_0061A850(int,int); virtual int s103_0061A850(int,int); virtual int s104_0061A850(int,int); virtual int s105_0061A850(int,int); virtual int s106_0061A850(int,int); virtual int s107_0061A850(int,int); virtual int s108_0061A850(int,int); virtual int s109_0061A850(int,int); virtual int s110_0061A850(int,int); virtual int s111_0061A850(int,int); virtual int s112_0061A850(int,int); virtual int s113_0061A850(int,int); virtual int s114_0061A850(int,int); virtual int s115_0061A850(int,int); virtual int s116_0061A850(int,int); virtual int s117_0061A850(int,int); virtual int s118_0061A850(int,int); virtual int s119_0061A850(int,int); virtual int s120_0061A850(int,int); virtual int s121_0061A850(int,int); virtual int s122_0061A850(int,int); virtual int s123_0061A850(int,int); virtual int s124_0061A850(int,int); virtual int s125_0061A850(int,int); virtual int s126_0061A850(int,int); virtual int s127_0061A850(int,int); };
struct V3_0061A850 { virtual int s0_0061A850(int,int,int); virtual int s1(int,int,int); virtual int s2(int,int,int); virtual int s3_0061A850(int,int,int); virtual int s4_0061A850(int,int,int); virtual int s5_0061A850(int,int,int); virtual int s6_0061A850(int,int,int); virtual int s7_0061A850(int,int,int); virtual int s8_0061A850(int,int,int); virtual int s9_0061A850(int,int,int); virtual int s10_0061A850(int,int,int); virtual int s11_0061A850(int,int,int); virtual int s12_0061A850(int,int,int); virtual int s13_0061A850(int,int,int); virtual int s14_0061A850(int,int,int); virtual int s15_0061A850(int,int,int); virtual int s16_0061A850(int,int,int); virtual int s17_0061A850(int,int,int); virtual int s18_0061A850(int,int,int); virtual int s19_0061A850(int,int,int); virtual int s20_0061A850(int,int,int); virtual int s21_0061A850(int,int,int); virtual int s22_0061A850(int,int,int); virtual int s23_0061A850(int,int,int); virtual int s24_0061A850(int,int,int); virtual int s25_0061A850(int,int,int); virtual int s26_0061A850(int,int,int); virtual int s27_0061A850(int,int,int); virtual int s28_0061A850(int,int,int); virtual int s29_0061A850(int,int,int); virtual int s30_0061A850(int,int,int); virtual int s31_0061A850(int,int,int); virtual int s32_0061A850(int,int,int); virtual int s33_0061A850(int,int,int); virtual int s34_0061A850(int,int,int); virtual int s35_0061A850(int,int,int); virtual int s36_0061A850(int,int,int); virtual int s37_0061A850(int,int,int); virtual int s38_0061A850(int,int,int); virtual int s39_0061A850(int,int,int); virtual int s40_0061A850(int,int,int); virtual int s41_0061A850(int,int,int); virtual int s42_0061A850(int,int,int); virtual int s43_0061A850(int,int,int); virtual int s44_0061A850(int,int,int); virtual int s45_0061A850(int,int,int); virtual int s46_0061A850(int,int,int); virtual int s47_0061A850(int,int,int); virtual int s48_0061A850(int,int,int); virtual int s49_0061A850(int,int,int); virtual int s50_0061A850(int,int,int); virtual int s51_0061A850(int,int,int); virtual int s52_0061A850(int,int,int); virtual int s53_0061A850(int,int,int); virtual int s54_0061A850(int,int,int); virtual int s55_0061A850(int,int,int); virtual int s56_0061A850(int,int,int); virtual int s57_0061A850(int,int,int); virtual int s58_0061A850(int,int,int); virtual int s59_0061A850(int,int,int); virtual int s60_0061A850(int,int,int); virtual int s61_0061A850(int,int,int); virtual int s62_0061A850(int,int,int); virtual int s63_0061A850(int,int,int); virtual int s64_0061A850(int,int,int); virtual int s65_0061A850(int,int,int); virtual int s66_0061A850(int,int,int); virtual int s67_0061A850(int,int,int); virtual int s68_0061A850(int,int,int); virtual int s69_0061A850(int,int,int); virtual int s70_0061A850(int,int,int); virtual int s71_0061A850(int,int,int); virtual int s72_0061A850(int,int,int); virtual int s73_0061A850(int,int,int); virtual int s74_0061A850(int,int,int); virtual int s75_0061A850(int,int,int); virtual int s76_0061A850(int,int,int); virtual int s77_0061A850(int,int,int); virtual int s78_0061A850(int,int,int); virtual int s79_0061A850(int,int,int); virtual int s80_0061A850(int,int,int); virtual int s81_0061A850(int,int,int); virtual int s82_0061A850(int,int,int); virtual int s83_0061A850(int,int,int); virtual int s84_0061A850(int,int,int); virtual int s85_0061A850(int,int,int); virtual int s86_0061A850(int,int,int); virtual int s87_0061A850(int,int,int); virtual int s88_0061A850(int,int,int); virtual int s89_0061A850(int,int,int); virtual int s90_0061A850(int,int,int); virtual int s91_0061A850(int,int,int); virtual int s92_0061A850(int,int,int); virtual int s93_0061A850(int,int,int); virtual int s94_0061A850(int,int,int); virtual int s95_0061A850(int,int,int); virtual int s96_0061A850(int,int,int); virtual int s97_0061A850(int,int,int); virtual int s98_0061A850(int,int,int); virtual int s99_0061A850(int,int,int); virtual int s100_0061A850(int,int,int); virtual int s101_0061A850(int,int,int); virtual int s102_0061A850(int,int,int); virtual int s103_0061A850(int,int,int); virtual int s104_0061A850(int,int,int); virtual int s105_0061A850(int,int,int); virtual int s106_0061A850(int,int,int); virtual int s107_0061A850(int,int,int); virtual int s108_0061A850(int,int,int); virtual int s109_0061A850(int,int,int); virtual int s110_0061A850(int,int,int); virtual int s111_0061A850(int,int,int); virtual int s112_0061A850(int,int,int); virtual int s113_0061A850(int,int,int); virtual int s114_0061A850(int,int,int); virtual int s115_0061A850(int,int,int); virtual int s116_0061A850(int,int,int); virtual int s117_0061A850(int,int,int); virtual int s118_0061A850(int,int,int); virtual int s119_0061A850(int,int,int); virtual int s120_0061A850(int,int,int); virtual int s121_0061A850(int,int,int); virtual int s122_0061A850(int,int,int); virtual int s123_0061A850(int,int,int); virtual int s124_0061A850(int,int,int); virtual int s125_0061A850(int,int,int); virtual int s126_0061A850(int,int,int); virtual int s127_0061A850(int,int,int); };
struct V4_0061A850 { virtual int s0_0061A850(int,int,int,int); virtual int s1(int,int,int,int); virtual int s2(int,int,int,int); virtual int s3_0061A850(int,int,int,int); virtual int s4_0061A850(int,int,int,int); virtual int s5_0061A850(int,int,int,int); virtual int s6_0061A850(int,int,int,int); virtual int s7_0061A850(int,int,int,int); virtual int s8_0061A850(int,int,int,int); virtual int s9_0061A850(int,int,int,int); virtual int s10_0061A850(int,int,int,int); virtual int s11_0061A850(int,int,int,int); virtual int s12_0061A850(int,int,int,int); virtual int s13_0061A850(int,int,int,int); virtual int s14_0061A850(int,int,int,int); virtual int s15_0061A850(int,int,int,int); virtual int s16_0061A850(int,int,int,int); virtual int s17_0061A850(int,int,int,int); virtual int s18_0061A850(int,int,int,int); virtual int s19_0061A850(int,int,int,int); virtual int s20_0061A850(int,int,int,int); virtual int s21_0061A850(int,int,int,int); virtual int s22_0061A850(int,int,int,int); virtual int s23_0061A850(int,int,int,int); virtual int s24_0061A850(int,int,int,int); virtual int s25_0061A850(int,int,int,int); virtual int s26_0061A850(int,int,int,int); virtual int s27_0061A850(int,int,int,int); virtual int s28_0061A850(int,int,int,int); virtual int s29_0061A850(int,int,int,int); virtual int s30_0061A850(int,int,int,int); virtual int s31_0061A850(int,int,int,int); virtual int s32_0061A850(int,int,int,int); virtual int s33_0061A850(int,int,int,int); virtual int s34_0061A850(int,int,int,int); virtual int s35_0061A850(int,int,int,int); virtual int s36_0061A850(int,int,int,int); virtual int s37_0061A850(int,int,int,int); virtual int s38_0061A850(int,int,int,int); virtual int s39_0061A850(int,int,int,int); virtual int s40_0061A850(int,int,int,int); virtual int s41_0061A850(int,int,int,int); virtual int s42_0061A850(int,int,int,int); virtual int s43_0061A850(int,int,int,int); virtual int s44_0061A850(int,int,int,int); virtual int s45_0061A850(int,int,int,int); virtual int s46_0061A850(int,int,int,int); virtual int s47_0061A850(int,int,int,int); virtual int s48_0061A850(int,int,int,int); virtual int s49_0061A850(int,int,int,int); virtual int s50_0061A850(int,int,int,int); virtual int s51_0061A850(int,int,int,int); virtual int s52_0061A850(int,int,int,int); virtual int s53_0061A850(int,int,int,int); virtual int s54_0061A850(int,int,int,int); virtual int s55_0061A850(int,int,int,int); virtual int s56_0061A850(int,int,int,int); virtual int s57_0061A850(int,int,int,int); virtual int s58_0061A850(int,int,int,int); virtual int s59_0061A850(int,int,int,int); virtual int s60_0061A850(int,int,int,int); virtual int s61_0061A850(int,int,int,int); virtual int s62_0061A850(int,int,int,int); virtual int s63_0061A850(int,int,int,int); virtual int s64_0061A850(int,int,int,int); virtual int s65_0061A850(int,int,int,int); virtual int s66_0061A850(int,int,int,int); virtual int s67_0061A850(int,int,int,int); virtual int s68_0061A850(int,int,int,int); virtual int s69_0061A850(int,int,int,int); virtual int s70_0061A850(int,int,int,int); virtual int s71_0061A850(int,int,int,int); virtual int s72_0061A850(int,int,int,int); virtual int s73_0061A850(int,int,int,int); virtual int s74_0061A850(int,int,int,int); virtual int s75_0061A850(int,int,int,int); virtual int s76_0061A850(int,int,int,int); virtual int s77_0061A850(int,int,int,int); virtual int s78_0061A850(int,int,int,int); virtual int s79_0061A850(int,int,int,int); virtual int s80_0061A850(int,int,int,int); virtual int s81_0061A850(int,int,int,int); virtual int s82_0061A850(int,int,int,int); virtual int s83_0061A850(int,int,int,int); virtual int s84_0061A850(int,int,int,int); virtual int s85_0061A850(int,int,int,int); virtual int s86_0061A850(int,int,int,int); virtual int s87_0061A850(int,int,int,int); virtual int s88_0061A850(int,int,int,int); virtual int s89_0061A850(int,int,int,int); virtual int s90_0061A850(int,int,int,int); virtual int s91_0061A850(int,int,int,int); virtual int s92_0061A850(int,int,int,int); virtual int s93_0061A850(int,int,int,int); virtual int s94_0061A850(int,int,int,int); virtual int s95_0061A850(int,int,int,int); virtual int s96_0061A850(int,int,int,int); virtual int s97_0061A850(int,int,int,int); virtual int s98_0061A850(int,int,int,int); virtual int s99_0061A850(int,int,int,int); virtual int s100_0061A850(int,int,int,int); virtual int s101_0061A850(int,int,int,int); virtual int s102_0061A850(int,int,int,int); virtual int s103_0061A850(int,int,int,int); virtual int s104_0061A850(int,int,int,int); virtual int s105_0061A850(int,int,int,int); virtual int s106_0061A850(int,int,int,int); virtual int s107_0061A850(int,int,int,int); virtual int s108_0061A850(int,int,int,int); virtual int s109_0061A850(int,int,int,int); virtual int s110_0061A850(int,int,int,int); virtual int s111_0061A850(int,int,int,int); virtual int s112_0061A850(int,int,int,int); virtual int s113_0061A850(int,int,int,int); virtual int s114_0061A850(int,int,int,int); virtual int s115_0061A850(int,int,int,int); virtual int s116_0061A850(int,int,int,int); virtual int s117_0061A850(int,int,int,int); virtual int s118_0061A850(int,int,int,int); virtual int s119_0061A850(int,int,int,int); virtual int s120_0061A850(int,int,int,int); virtual int s121_0061A850(int,int,int,int); virtual int s122_0061A850(int,int,int,int); virtual int s123_0061A850(int,int,int,int); virtual int s124_0061A850(int,int,int,int); virtual int s125_0061A850(int,int,int,int); virtual int s126_0061A850(int,int,int,int); virtual int s127_0061A850(int,int,int,int); };
struct V5_0061A850 { virtual int s0_0061A850(int,int,int,int,int); virtual int s1(int,int,int,int,int); virtual int s2(int,int,int,int,int); virtual int s3_0061A850(int,int,int,int,int); virtual int s4_0061A850(int,int,int,int,int); virtual int s5_0061A850(int,int,int,int,int); virtual int s6_0061A850(int,int,int,int,int); virtual int s7_0061A850(int,int,int,int,int); virtual int s8_0061A850(int,int,int,int,int); virtual int s9_0061A850(int,int,int,int,int); virtual int s10_0061A850(int,int,int,int,int); virtual int s11_0061A850(int,int,int,int,int); virtual int s12_0061A850(int,int,int,int,int); virtual int s13_0061A850(int,int,int,int,int); virtual int s14_0061A850(int,int,int,int,int); virtual int s15_0061A850(int,int,int,int,int); virtual int s16_0061A850(int,int,int,int,int); virtual int s17_0061A850(int,int,int,int,int); virtual int s18_0061A850(int,int,int,int,int); virtual int s19_0061A850(int,int,int,int,int); virtual int s20_0061A850(int,int,int,int,int); virtual int s21_0061A850(int,int,int,int,int); virtual int s22_0061A850(int,int,int,int,int); virtual int s23_0061A850(int,int,int,int,int); virtual int s24_0061A850(int,int,int,int,int); virtual int s25_0061A850(int,int,int,int,int); virtual int s26_0061A850(int,int,int,int,int); virtual int s27_0061A850(int,int,int,int,int); virtual int s28_0061A850(int,int,int,int,int); virtual int s29_0061A850(int,int,int,int,int); virtual int s30_0061A850(int,int,int,int,int); virtual int s31_0061A850(int,int,int,int,int); virtual int s32_0061A850(int,int,int,int,int); virtual int s33_0061A850(int,int,int,int,int); virtual int s34_0061A850(int,int,int,int,int); virtual int s35_0061A850(int,int,int,int,int); virtual int s36_0061A850(int,int,int,int,int); virtual int s37_0061A850(int,int,int,int,int); virtual int s38_0061A850(int,int,int,int,int); virtual int s39_0061A850(int,int,int,int,int); virtual int s40_0061A850(int,int,int,int,int); virtual int s41_0061A850(int,int,int,int,int); virtual int s42_0061A850(int,int,int,int,int); virtual int s43_0061A850(int,int,int,int,int); virtual int s44_0061A850(int,int,int,int,int); virtual int s45_0061A850(int,int,int,int,int); virtual int s46_0061A850(int,int,int,int,int); virtual int s47_0061A850(int,int,int,int,int); virtual int s48_0061A850(int,int,int,int,int); virtual int s49_0061A850(int,int,int,int,int); virtual int s50_0061A850(int,int,int,int,int); virtual int s51_0061A850(int,int,int,int,int); virtual int s52_0061A850(int,int,int,int,int); virtual int s53_0061A850(int,int,int,int,int); virtual int s54_0061A850(int,int,int,int,int); virtual int s55_0061A850(int,int,int,int,int); virtual int s56_0061A850(int,int,int,int,int); virtual int s57_0061A850(int,int,int,int,int); virtual int s58_0061A850(int,int,int,int,int); virtual int s59_0061A850(int,int,int,int,int); virtual int s60_0061A850(int,int,int,int,int); virtual int s61_0061A850(int,int,int,int,int); virtual int s62_0061A850(int,int,int,int,int); virtual int s63_0061A850(int,int,int,int,int); virtual int s64_0061A850(int,int,int,int,int); virtual int s65_0061A850(int,int,int,int,int); virtual int s66_0061A850(int,int,int,int,int); virtual int s67_0061A850(int,int,int,int,int); virtual int s68_0061A850(int,int,int,int,int); virtual int s69_0061A850(int,int,int,int,int); virtual int s70_0061A850(int,int,int,int,int); virtual int s71_0061A850(int,int,int,int,int); virtual int s72_0061A850(int,int,int,int,int); virtual int s73_0061A850(int,int,int,int,int); virtual int s74_0061A850(int,int,int,int,int); virtual int s75_0061A850(int,int,int,int,int); virtual int s76_0061A850(int,int,int,int,int); virtual int s77_0061A850(int,int,int,int,int); virtual int s78_0061A850(int,int,int,int,int); virtual int s79_0061A850(int,int,int,int,int); virtual int s80_0061A850(int,int,int,int,int); virtual int s81_0061A850(int,int,int,int,int); virtual int s82_0061A850(int,int,int,int,int); virtual int s83_0061A850(int,int,int,int,int); virtual int s84_0061A850(int,int,int,int,int); virtual int s85_0061A850(int,int,int,int,int); virtual int s86_0061A850(int,int,int,int,int); virtual int s87_0061A850(int,int,int,int,int); virtual int s88_0061A850(int,int,int,int,int); virtual int s89_0061A850(int,int,int,int,int); virtual int s90_0061A850(int,int,int,int,int); virtual int s91_0061A850(int,int,int,int,int); virtual int s92_0061A850(int,int,int,int,int); virtual int s93_0061A850(int,int,int,int,int); virtual int s94_0061A850(int,int,int,int,int); virtual int s95_0061A850(int,int,int,int,int); virtual int s96_0061A850(int,int,int,int,int); virtual int s97_0061A850(int,int,int,int,int); virtual int s98_0061A850(int,int,int,int,int); virtual int s99_0061A850(int,int,int,int,int); virtual int s100_0061A850(int,int,int,int,int); virtual int s101_0061A850(int,int,int,int,int); virtual int s102_0061A850(int,int,int,int,int); virtual int s103_0061A850(int,int,int,int,int); virtual int s104_0061A850(int,int,int,int,int); virtual int s105_0061A850(int,int,int,int,int); virtual int s106_0061A850(int,int,int,int,int); virtual int s107_0061A850(int,int,int,int,int); virtual int s108_0061A850(int,int,int,int,int); virtual int s109_0061A850(int,int,int,int,int); virtual int s110_0061A850(int,int,int,int,int); virtual int s111_0061A850(int,int,int,int,int); virtual int s112_0061A850(int,int,int,int,int); virtual int s113_0061A850(int,int,int,int,int); virtual int s114_0061A850(int,int,int,int,int); virtual int s115_0061A850(int,int,int,int,int); virtual int s116_0061A850(int,int,int,int,int); virtual int s117_0061A850(int,int,int,int,int); virtual int s118_0061A850(int,int,int,int,int); virtual int s119_0061A850(int,int,int,int,int); virtual int s120_0061A850(int,int,int,int,int); virtual int s121_0061A850(int,int,int,int,int); virtual int s122_0061A850(int,int,int,int,int); virtual int s123_0061A850(int,int,int,int,int); virtual int s124_0061A850(int,int,int,int,int); virtual int s125_0061A850(int,int,int,int,int); virtual int s126_0061A850(int,int,int,int,int); virtual int s127_0061A850(int,int,int,int,int); };
#define VC0(o,n) ((V0_0061A850*)(o))->s##n()
#define VC1(o,n,a0) ((V1_0061A850*)(o))->s##n((int)(a0))
#define VC2(o,n,a0,a1) ((V2_0061A850*)(o))->s##n((int)(a0),(int)(a1))
#define VC3(o,n,a0,a1,a2) ((V3_0061A850*)(o))->s##n((int)(a0),(int)(a1),(int)(a2))
#define VC4(o,n,a0,a1,a2,a3) ((V4_0061A850*)(o))->s##n((int)(a0),(int)(a1),(int)(a2),(int)(a3))
#define VC5(o,n,a0,a1,a2,a3,a4) ((V5_0061A850*)(o))->s##n((int)(a0),(int)(a1),(int)(a2),(int)(a3),(int)(a4))

#define FUN_007d4530_0061A850(a) FUN_007d4530_0061A850((int)arg2,0,(int)(a))
#define FUN_007d2d20_0061A850() FUN_007d2d20_0061A850((int)arg2)
#define FUN_007d3290_0061A850() FUN_007d3290_0061A850((int)arg2)
#define FUN_007d31b0_0061A850(a) FUN_007d31b0_0061A850((int)arg2,0,(int)(a))
#define FUN_007d41e0_0061A850(a,b,c) FUN_007d41e0_0061A850((int)arg2,0,(int)(a),(int)(b),(int)(c))
#define FUN_007d4280_0061A850(a,b,c) FUN_007d4280_0061A850((int)arg2,0,(int)(a),(int)(b),(int)(c))
#define FUN_007d2970_0061A850(a,b,c) FUN_007d2970_0061A850((int)arg2,0,(int)(a),(int)(b),(int)(c))
#define FUN_007d29f0_0061A850(a,b,c) FUN_007d29f0_0061A850((int)arg2,0,(int)(a),(int)(b),(int)(c))
#define FUN_007d4070_0061A850(a,b) FUN_007d4070_0061A850((int)arg2,0,(int)(a),(int)(b))
#define FUN_007d2990_0061A850(a,b,c,d) FUN_007d2990_0061A850((int)arg2,0,(int)(a),(int)(b),(int)(c),(int)(d))
//@@block 0061A850
extern undefined DAT_00b0b374_0061A850; extern undefined DAT_00b43cf4_0061A850; extern undefined DAT_00b45260_0061A850;
extern undefined DAT_00b45268_0061A850; extern undefined DAT_00b45270_0061A850; extern undefined DAT_00b0b388_0061A850;
extern undefined DAT_00aa7d34_0061A850; extern undefined DAT_00aa7d28_0061A850;
#define G1_0061A850(p) virtual void p();
#define G5_0061A850(p) G1_0061A850(p##0) G1_0061A850(p##1) G1_0061A850(p##2) G1_0061A850(p##3) G1_0061A850(p##4)
#define G10_0061A850(p) G5_0061A850(p##a) G5_0061A850(p##b)
struct g22a_DC_0061A850 {
    char pad_0xad0[0x14]; int f14; char pad_0xad18[0x2c]; int f44;
    void SetRenderState(void*);
    void ResetModelViewTransform();
    void SetSelfLitShade(void*);
    void ResetShade();
    int SetTexWrapModes(int, int, int);
    void SetTexFiltering(int, int, int);
    void SetVertexBuffer(int, int, void*);
    void SetTexture(int, int);
    void DrawPrimsIndexed(int, int, short*);
    void DrawPrims(int, int, int, float*);
};
struct g22a_Sub_0061A850 { int a; unsigned mask; };
struct g22a_Info_0061A850 { unsigned char count; char pad_u1[7]; unsigned mask; g22a_Sub_0061A850* arr; };
struct g22a_Elem_0061A850 { int id; float v[18]; };
struct g22a_Cam_0061A850 {
    G10_0061A850(a) G10_0061A850(b) G10_0061A850(c) virtual float Dist(float, float);
    G10_0061A850(d) G10_0061A850(e) G10_0061A850(f) G10_0061A850(g) G10_0061A850(h) G1_0061A850(i0) G1_0061A850(i1) virtual bool UseDist();
};
struct g22a_A_0061A850 {
    G5_0061A850(a) G1_0061A850(b0) G1_0061A850(b1) G1_0061A850(b2)
    virtual bool HasFlag_0061A850(unsigned);
    virtual bool HasAnyFlag_0061A850(unsigned);
    G10_0061A850(c) G10_0061A850(d) G10_0061A850(e) G5_0061A850(f)
    virtual g22a_Info_0061A850* GetInfo_0061A850();
    G10_0061A850(g) G10_0061A850(h) G1_0061A850(i0) G1_0061A850(i1) G1_0061A850(i2)
    virtual bool HasExtra_0061A850();
    G5_0061A850(j) G1_0061A850(k0)
    virtual void DrawExtra_0061A850(g22a_DC_0061A850*, bool, void*, bool);
    virtual int** GetTex_0061A850(int, int);
    virtual void Prepare_0061A850(g22a_DC_0061A850*);
    virtual void SetLight_0061A850(int);
};
struct g22a_B_0061A850 {
    G10_0061A850(a) G5_0061A850(b) G1_0061A850(c0)
    virtual int GetHighlight_0061A850();
    char pad_u2[0x94];
    char vb[0xf];
    unsigned char fab;
    char pad_u3[0x50];
    int fc;
    int f100;
    char p2;
    unsigned char f105;
    char pad_u4[0x12];
    g22a_Elem_0061A850* begin;
    g22a_Elem_0061A850* end;
    char pad_u5[0x5c];
};
struct g22a_C_0061A850 { virtual int Draw(g22a_DC_0061A850*, bool); };
struct g22a_Occ_0061A850 : g22a_A_0061A850, g22a_B_0061A850, g22a_C_0061A850 { int Draw(g22a_DC_0061A850*, bool); };
#undef FUN_007d4530
#pragma code_seg(".text$0061A850")
int g22a_Occ_0061A850::Draw(g22a_DC_0061A850* dc, bool hl)
{
    void* rs;
    int** tex[2];
    if (*(int*)&DAT_00b0b374_0061A850 != dc->f14)
        Prepare_0061A850(dc);
    if (!HasFlag_0061A850(0x8000))
        SetLight_0061A850(dc->f44);
    rs = &DAT_00b45260_0061A850;
    if (HasFlag_0061A850(0x80000) || (HasFlag_0061A850(0x40000000) && fab == 0xff)) {
        g22a_Info_0061A850* info = GetInfo_0061A850();
        unsigned m = info->mask;
        for (unsigned char k = 0; k < info->count; k++)
            m |= info->arr[k].mask;
        if (m != 0x3010000 && m != 0x30100 && m != 0x301 && m != 0x1000003 && m != 0x1000000 &&
            m != 0x10000 && m != 0x100 && m != 1 && m != 0x3000000 && m != 0x30000 && m != 0x300 && m != 3)
            rs = &DAT_00b45268_0061A850;
    }
    dc->SetRenderState(rs);
    dc->ResetModelViewTransform();
    if (hl) {
        if (!GetHighlight_0061A850())
            return 1;
        dc->SetSelfLitShade(&DAT_00b0b388_0061A850);
    } else {
        dc->ResetShade();
    }
    if (HasAnyFlag_0061A850(0x6000000)) {
        tex[0] = f100 ? GetTex_0061A850(f100, 0) : 0;
        tex[1] = GetTex_0061A850(fc + f105 * 16, fc);
        if (tex[1]) {
            dc->SetTexWrapModes(2, 2, 0);
            dc->SetTexFiltering(1, 1, 0);
            dc->SetVertexBuffer(10, 4, vb);
            for (int i = 0; i < 2; i++) {
                if (tex[i]) {
                    dc->SetTexture(**tex[i], 0);
                    short* idx = HasFlag_0061A850(0x1000000) ? (short*)&DAT_00aa7d34_0061A850 : (short*)&DAT_00aa7d28_0061A850;
                    if (HasFlag_0061A850(0x2000000))
                        dc->DrawPrimsIndexed(0, 3, idx);
                    if (HasFlag_0061A850(0x4000000))
                        dc->DrawPrimsIndexed(0, 3, idx + 3);
                    if (hl) {
                        dc->SetRenderState(&DAT_00b45270_0061A850);
                        dc->SetTexWrapModes(2, 2, 0);
                        dc->SetTexFiltering(1, 1, 0);
                        if (HasFlag_0061A850(0x2000000))
                            dc->DrawPrimsIndexed(0, 3, idx);
                        if (HasFlag_0061A850(0x4000000))
                            dc->DrawPrimsIndexed(0, 3, idx + 3);
                        dc->SetRenderState(rs);
                    }
                }
            }
            bool b = HasExtra_0061A850();
            if (b)
                DrawExtra_0061A850(dc, hl, rs, b);
        }
    }
    if (begin != end) {
        dc->SetTexWrapModes(3, 3, 0);
        dc->SetTexFiltering(1, 1, 0);
        g22a_Cam_0061A850* cam = *(g22a_Cam_0061A850**)&DAT_00b43cf4_0061A850;
        bool useDist = cam->UseDist();
        g22a_Elem_0061A850* last = end;
        for (g22a_Elem_0061A850* e = begin; e != last; e++) {
            if (useDist && (*(g22a_Cam_0061A850**)&DAT_00b43cf4_0061A850)->Dist(e->v[0], e->v[2]) > e->v[1])
                continue;
            int** t = GetTex_0061A850(e->id, 0);
            if (!t)
                continue;
            dc->SetTexture(**t, 0);
            dc->DrawPrims(0, 10, 3, e->v);
            if (hl) {
                dc->SetRenderState(&DAT_00b45270_0061A850);
                dc->SetTexWrapModes(3, 3, 0);
                dc->SetTexFiltering(1, 1, 0);
                dc->DrawPrims(0, 10, 3, e->v);
                dc->SetRenderState(rs);
            }
        }
    }
    if (hl)
        dc->ResetShade();
    return 1;
}
#pragma code_seg()
















