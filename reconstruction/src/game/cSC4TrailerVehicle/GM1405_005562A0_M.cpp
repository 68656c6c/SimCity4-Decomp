typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
int FUN_0055f640(...);
int FUN_005d99a0(...);
int FUN_005da580(...);
extern unsigned char DAT_00000010;
extern unsigned char DAT_00a9c330;
extern unsigned char DAT_00b0a0a0;
extern unsigned char DAT_00b21d0c;
extern unsigned char DAT_00b21d10;
extern unsigned char DAT_00b21d38;
extern unsigned char DAT_00b22964;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43d3c;
extern unsigned char DAT_00b43da8;
extern unsigned char PTR_FUN_00a9bf3c;
extern unsigned char PTR_FUN_00a9bf4c;
extern unsigned char PTR_FUN_00a9bf60;
extern unsigned char PTR_FUN_00a9bfc4;
extern unsigned char PTR_FUN_00a9bfe0;
extern unsigned char PTR_FUN_00a9c068;
extern unsigned char PTR_FUN_00a9c364;
extern unsigned char PTR_FUN_00a9c374;
extern unsigned char PTR_FUN_00a9c388;
extern unsigned char PTR_FUN_00a9c3ec;
extern unsigned char PTR_FUN_00a9c408;
extern unsigned char PTR_FUN_00a9c490;
extern unsigned char PTR_FUN_00a9c808;
extern unsigned char PTR_FUN_00a9c818;
extern unsigned char PTR_FUN_00a9c830;
extern unsigned char PTR_FUN_00a9c894;
extern unsigned char PTR_FUN_00a9c8b0;
extern unsigned char PTR_FUN_00a9c938;


struct V1 { virtual int s0(int); virtual int s1(int); virtual int s2(int); virtual int s3(int); virtual int s4(int); virtual int s5(int); virtual int s6(int); virtual int s7(int); virtual int s8(int); virtual int s9(int); virtual int s10(int); virtual int s11(int); virtual int s12(int); virtual int s13(int); virtual int s14(int); virtual int s15(int); virtual int s16(int); virtual int s17(int); virtual int s18(int); virtual int s19(int); virtual int s20(int); virtual int s21(int); virtual int s22(int); virtual int s23(int); virtual int s24(int); virtual int s25(int); virtual int s26(int); virtual int s27(int); virtual int s28(int); virtual int s29(int); virtual int s30(int); virtual int s31(int); virtual int s32(int); virtual int s33(int); virtual int s34(int); virtual int s35(int); virtual int s36(int); virtual int s37(int); virtual int s38(int); virtual int s39(int); virtual int s40(int); virtual int s41(int); virtual int s42(int); virtual int s43(int); virtual int s44(int); virtual int s45(int); virtual int s46(int); virtual int s47(int); virtual int s48(int); virtual int s49(int); virtual int s50(int); virtual int s51(int); virtual int s52(int); virtual int s53(int); virtual int s54(int); virtual int s55(int); virtual int s56(int); virtual int s57(int); virtual int s58(int); virtual int s59(int); virtual int s60(int); virtual int s61(int); virtual int s62(int); virtual int s63(int); virtual int s64(int); virtual int s65(int); virtual int s66(int); virtual int s67(int); virtual int s68(int); virtual int s69(int); virtual int s70(int); virtual int s71(int); virtual int s72(int); virtual int s73(int); virtual int s74(int); virtual int s75(int); virtual int s76(int); virtual int s77(int); virtual int s78(int); virtual int s79(int); virtual int s80(int); virtual int s81(int); virtual int s82(int); virtual int s83(int); virtual int s84(int); virtual int s85(int); virtual int s86(int); virtual int s87(int); virtual int s88(int); virtual int s89(int); virtual int s90(int); virtual int s91(int); virtual int s92(int); virtual int s93(int); virtual int s94(int); virtual int s95(int); virtual int s96(int); virtual int s97(int); virtual int s98(int); virtual int s99(int); virtual int s100(int); virtual int s101(int); virtual int s102(int); virtual int s103(int); virtual int s104(int); virtual int s105(int); virtual int s106(int); virtual int s107(int); virtual int s108(int); virtual int s109(int); virtual int s110(int); virtual int s111(int); virtual int s112(int); virtual int s113(int); virtual int s114(int); virtual int s115(int); virtual int s116(int); virtual int s117(int); virtual int s118(int); virtual int s119(int); virtual int s120(int); virtual int s121(int); virtual int s122(int); virtual int s123(int); virtual int s124(int); virtual int s125(int); virtual int s126(int); virtual int s127(int); };
#define VC1(o,n,a0) ((V1*)(o))->s##n((int)(a0))

struct T5562 { char FUN_0055f640(int*); };
// Offsets are counted from the interface part at +8 of the object, where "this" points.
class cSC4TrailerVehicle_005562A0
{
public:
  unsigned char Write(int *stream);

  char unknown_0x000[0x2b0];
  int *unknown_0x2b0;
  int *unknown_0x2b4;
  char unknown_0x2b8[0x4];
  int *unknown_0x2bc;
  int *unknown_0x2c0;
  char unknown_0x2c4[0x4];
  unsigned int unknown_0x2c8;
  char unknown_0x2cc[0x8];
  int unknown_0x2d4;
  int unknown_0x2d8;
};

#pragma code_seg(".text$005562A0")
unsigned char cSC4TrailerVehicle_005562A0::Write(int *stream)
{
    // KEEP-WORSE
    VC1(stream,7,2);
    char r = reinterpret_cast<T5562*>(this)->FUN_0055f640(stream);
    if (r)
    {
        VC1(stream,9,unknown_0x2c0 - unknown_0x2bc);
        for (int *p = unknown_0x2bc; p != unknown_0x2c0; p++)
        {
            FUN_005d99a0(stream,*p);
        }
        uint n = unknown_0x2b4 - unknown_0x2b0;
        VC1(stream,9,n);
        for (uint i = 0; i < n; i++)
        {
            VC1(stream,9,(unknown_0x2b0)[i]);
        }
        FUN_005da580(stream,&unknown_0x2c8);
        FUN_005d99a0(stream,unknown_0x2d4);
        VC1(stream,9,unknown_0x2d8);
    }
    return r;
}
#pragma code_seg()




