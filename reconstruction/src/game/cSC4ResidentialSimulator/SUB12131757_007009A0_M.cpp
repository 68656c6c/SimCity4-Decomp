typedef unsigned int uint; typedef unsigned char byte; typedef unsigned short ushort;
typedef long long longlong;
typedef int code(...); typedef int bool32;
typedef unsigned int uint32_t; typedef int int32_t;
 typedef unsigned short wchar_t; typedef unsigned int size_t; extern uint ExceptionList;
typedef struct _iobuf FILE; typedef int BOOL; typedef struct _tiddata *_ptiddata;
uint FUN_004fba20(...);
uint FUN_005d9730(...);
uint FUN_006f7ba0(...);
uint FUN_00700490(...);
extern unsigned char DAT_00ab2f3c;
extern unsigned char DAT_00b0d454;
extern unsigned char DAT_00b207e4;
extern unsigned char DAT_00b43c94;
extern unsigned char DAT_00b43cac;
extern unsigned char DAT_00b43cb0;
extern unsigned char DAT_00b43ccc;
extern unsigned char DAT_00b43cf4;
extern unsigned char DAT_00b43d0c;
extern unsigned char DAT_00b4afc0;
extern unsigned char PTR_DAT_00b0d458;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00ab2d1c;
extern unsigned char PTR_FUN_00ab2d34;
extern unsigned char PTR_FUN_00ab2d94;
extern unsigned char PTR_FUN_00ab2dac;
extern unsigned char PTR_FUN_00ab2dc0;
extern unsigned char PTR_FUN_00ab2e10;
extern unsigned char PTR_PTR_00ab2d50;
extern unsigned char PTR_s_SimDate_00b0d45c;
extern uint iRam00000000;

/* mac: cSC4ResidentialSimulator::Read (mac 0017e2c8, fp) */

struct V1 { virtual int s0(int); virtual int s1(int); virtual int s2(int); virtual int s3(int); virtual int s4(int); virtual int s5(int); virtual int s6(int); virtual int s7(int); virtual int s8(int); virtual int s9(int); virtual int s10(int); virtual int s11(int); virtual int s12(int); virtual int s13(int); virtual int s14(int); virtual int s15(int); virtual int s16(int); virtual int s17(int); virtual int s18(int); virtual int s19(int); virtual int s20(int); virtual int s21(int); virtual int s22(int); virtual int s23(int); virtual int s24(int); virtual int s25(int); virtual int s26(int); virtual int s27(int); virtual int s28(int); virtual int s29(int); virtual int s30(int); virtual int s31(int); virtual int s32(int); virtual int s33(int); virtual int s34(int); virtual int s35(int); virtual int s36(int); virtual int s37(int); virtual int s38(int); virtual int s39(int); virtual int s40(int); virtual int s41(int); virtual int s42(int); virtual int s43(int); virtual int s44(int); virtual int s45(int); virtual int s46(int); virtual int s47(int); virtual int s48(int); virtual int s49(int); virtual int s50(int); virtual int s51(int); virtual int s52(int); virtual int s53(int); virtual int s54(int); virtual int s55(int); virtual int s56(int); virtual int s57(int); virtual int s58(int); virtual int s59(int); virtual int s60(int); virtual int s61(int); virtual int s62(int); virtual int s63(int); virtual int s64(int); virtual int s65(int); virtual int s66(int); virtual int s67(int); virtual int s68(int); virtual int s69(int); virtual int s70(int); virtual int s71(int); virtual int s72(int); virtual int s73(int); virtual int s74(int); virtual int s75(int); virtual int s76(int); virtual int s77(int); virtual int s78(int); virtual int s79(int); virtual int s80(int); virtual int s81(int); virtual int s82(int); virtual int s83(int); virtual int s84(int); virtual int s85(int); virtual int s86(int); virtual int s87(int); virtual int s88(int); virtual int s89(int); virtual int s90(int); virtual int s91(int); virtual int s92(int); virtual int s93(int); virtual int s94(int); virtual int s95(int); virtual int s96(int); virtual int s97(int); virtual int s98(int); virtual int s99(int); virtual int s100(int); virtual int s101(int); virtual int s102(int); virtual int s103(int); virtual int s104(int); virtual int s105(int); virtual int s106(int); virtual int s107(int); virtual int s108(int); virtual int s109(int); virtual int s110(int); virtual int s111(int); virtual int s112(int); virtual int s113(int); virtual int s114(int); virtual int s115(int); virtual int s116(int); virtual int s117(int); virtual int s118(int); virtual int s119(int); virtual int s120(int); virtual int s121(int); virtual int s122(int); virtual int s123(int); virtual int s124(int); virtual int s125(int); virtual int s126(int); virtual int s127(int); };
#define VC1(o,n,a0) ((V1*)(o))->s##n((int)(a0))

struct TC_004fba20_3 { int FUN_004fba20(int,int,int); };
int __cdecl ABI_005db3c0(int,int);
struct TC_00700490_1 { char FUN_00700490(int); };
int __cdecl ABI_005da410(int,int);
int __cdecl ABI_005d9fa0(int,int);
struct TC_006f7ba0_3 { char FUN_006f7ba0(int,int,int); };
int _memmove(...);
struct VI700 {
  int *b, *e, *c;
  struct It { int *p; __forceinline It(int *q) : p(q) {} __forceinline It(const It &o) : p(o.p) {} };
  static __forceinline int *copy_(It first, It last, int *result) {
    return (last.p == first.p) ? result :
      (int *)((char *)_memmove(result, first.p, (char *)last.p - (char *)first.p) + ((char *)last.p - (char *)first.p));
  }
  __forceinline int *erase_(int *first, int *last) {
    return copy_(It(last), It(e), first);
  }
  __forceinline uint size_() const { return e - b; }
  __forceinline int& at_(uint i) { return b[i]; }
  __forceinline int* begin_() { return b; }
  __forceinline int* end_() { return e; }
  __forceinline void resize_(uint n, int *val) {
    uint sz = e - b;
    if (n < sz) {
      e = erase_(b + n, e);
    }
    else {
      ((TC_004fba20_3*)this)->FUN_004fba20((int)e, n - sz, (int)val);
    }
  }
};
#define RD700(a) FUN_005d9730(stream, 0xc9bd939a, (a), 0)
struct R700 { long l,t,r,b; __forceinline bool Bad() const { return l > 0 || t > 0 || r < 0 || b < 0; } };
// Offsets are counted from the interface part at +8 of the object, where "this" points.
class cSC4ResidentialSimulator_007009A0
{
public:
  char Read(int *stream);

  char unknown_0x000[0x5];
  char unknown_0x005;
  char unknown_0x006[0x26];
  unsigned int unknown_0x02c;
  unsigned int unknown_0x030;
  unsigned int unknown_0x034;
  unsigned int unknown_0x038;
  unsigned int unknown_0x03c;
  unsigned int unknown_0x040;
  char unknown_0x044[0x8];
  unsigned int unknown_0x04c;
  unsigned int unknown_0x050;
  char unknown_0x054[0x8];
  unsigned int unknown_0x05c;
  char unknown_0x060[0x8];
  unsigned int unknown_0x068;
  unsigned int unknown_0x06c;
  unsigned int unknown_0x070;
  int unknown_0x074[3];
  int unknown_0x080[3];
  int unknown_0x08c;
  int unknown_0x090;
  unsigned int unknown_0x094;
  unsigned int unknown_0x098;
  unsigned int unknown_0x09c;
  int unknown_0x0a0;
  char unknown_0x0a4[0x28];
  unsigned int unknown_0x0cc;
  char unknown_0x0d0[0x5c];
  unsigned int unknown_0x12c;
  char unknown_0x130[0x64];
  unsigned int unknown_0x194;
  unsigned int unknown_0x198;
  unsigned int unknown_0x19c;
  unsigned int unknown_0x1a0;
  char unknown_0x1a4[0x8];
  unsigned int unknown_0x1ac;
  char unknown_0x1b0[0x8];
  unsigned int unknown_0x1b8;
  char unknown_0x1bc[0x164];
  char unknown_0x320;
  char unknown_0x321[0x3];
  int unknown_0x324;
  int unknown_0x328;
  char unknown_0x32c[0x4];
  unsigned int unknown_0x330;
  char unknown_0x334[0xc];
  int unknown_0x340;
  int unknown_0x344;
  char unknown_0x348[0x70];
  char unknown_0x3b8;
  char unknown_0x3b9[0x7];
  char unknown_0x3c0;
  char unknown_0x3c1;
};

#pragma code_seg(".text$007009A0")
char cSC4ResidentialSimulator_007009A0::Read(int *stream)
{
    uint ver;
    int n, zero, tmp;
    long q;
    long c;
    long o;
    uint i;
    VI700 *v; // KEEP-WORSE (0x1b8 read order and edi-8 this fixed toward original)
    VC1(stream, 7, &ver);
    VC1(stream, 8, &unknown_0x02c);
    RD700(&unknown_0x030);
    RD700(&unknown_0x034);
    RD700(&unknown_0x038);
    VC1(stream, 8, &unknown_0x03c);
    c = 3;
    q = (long)&unknown_0x040;
    do
    {
        RD700(q);
        q = q + 4;
        c = c + -1;
    }
    while (c != 0);
    RD700(&unknown_0x04c);
    n = 1;
    VC1(stream, 9, &n);
    zero = 0;
    v = (VI700 *)(&unknown_0x050);
    v->resize_(n, &zero);
    for (i = 0; i < (uint)(v->e - v->b); i++)
    {
        RD700(&v->b[i]);
    }
    VC1(stream, 9, &n);
    v = (VI700 *)(&unknown_0x05c);
    zero = 0;
    v->resize_(n, &zero);
    for (i = 0; i < (uint)(v->e - v->b); ++i)
    {
        RD700(&v->b[i]);
    }
    RD700(&unknown_0x068);
    RD700(&unknown_0x06c);
    VC1(stream, 8, &unknown_0x070);
    for (c = 0; c < 3; c++) RD700((int)&unknown_0x074[c]);
    for (c = 0; c < 3; c++) RD700((int)&unknown_0x080[c]);
    VC1(stream, 12, &unknown_0x090);
    VC1(stream, 12, &unknown_0x094);
    VC1(stream, 9, &tmp);
    unknown_0x08c = tmp;
    VC1(stream, 5, &unknown_0x098);
    VC1(stream, 8, &unknown_0x09c);
    o = (long)this - 8;
    ((TC_006f7ba0_3*)o)->FUN_006f7ba0((int)stream, (int)(&unknown_0x0cc), ver);
    ((TC_006f7ba0_3*)o)->FUN_006f7ba0((int)stream, (int)(&unknown_0x12c), ver);
    ABI_005db3c0((int)stream, (int)(&unknown_0x194));
    ABI_005db3c0((int)stream, (int)(&unknown_0x198));
    ABI_005db3c0((int)stream, (int)(&unknown_0x19c));
#define VA ((VI700 *)(&unknown_0x1a0))
#define VB ((VI700 *)(&unknown_0x1ac))
    VC1(stream, 9, &n);
    ((TC_00700490_1*)VA)->FUN_00700490(n);
    for (i = 0; i < VA->size_(); i++)
        ABI_005db3c0((int)stream, (int)&VA->at_(i));
    VC1(stream, 9, &n);
    ((TC_00700490_1*)VB)->FUN_00700490(n);
    for (i = 0; i < VB->size_(); ++i)
        ABI_005db3c0((int)stream, (int)&VB->at_(i));
    ABI_005db3c0((int)stream, (int)(&unknown_0x1b8));
    if (*(ushort *)&ver >= 3)
    {
        ABI_005da410((int)stream, (int)(&unknown_0x320));
        VC1(stream, 11, &unknown_0x340);
        if (*(ushort *)&ver >= 4)
        {
            VC1(stream, 8, &unknown_0x0a0);
        }
    }
    else
    {
        unknown_0x324 = 0;
        unknown_0x328 = 0;
        unknown_0x320 = 0;
        if (((R700*)(&unknown_0x330))->Bad())
            unknown_0x320 = 2;
        unknown_0x340 = 0;
        unknown_0x344 = 0;
        if (unknown_0x08c == 4)
        {
            unknown_0x08c = 0xb;
        }
        unknown_0x0a0 = 0;
    }
    if (*(ushort *)&ver >= 7)
    {
        ABI_005d9fa0((int)stream, (int)(&unknown_0x3c0));
        ABI_005d9fa0((int)stream, (int)(&unknown_0x3c1));
    }
    else
    {
        unknown_0x3c1 = 0;
        unknown_0x3c0 = 0;
    }
    if (unknown_0x08c == 1)
    {
        unknown_0x08c = 0xd;
    }
    if (unknown_0x08c == 2)
    {
        unknown_0x08c = 0xe;
    }
    if (unknown_0x08c == 3)
    {
        unknown_0x08c = 0xf;
    }
    unknown_0x3b8 = 0;
    unknown_0x005 = 1;
    return 1;
}
#pragma code_seg()
