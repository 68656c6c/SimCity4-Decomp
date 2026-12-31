typedef unsigned int uint;
typedef long long longlong;
typedef int code(...);
typedef unsigned short wchar_t;
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */ void  ReadTuningParameters_0074B6A0();
uint FUN_005f4620(...);
uint FUN_005fd3c0(...);
uint FUN_005fd480(...);
uint FUN_005fd4f0(...);
uint FUN_005ff510(...);
uint FUN_005ffcc0(...);
uint FUN_0074b460(...);
extern unsigned char DAT_00b0d57c;
extern unsigned char DAT_00b0d580;
extern unsigned char DAT_00b0d584;
extern unsigned char DAT_00b0d588;
extern unsigned char DAT_00b0d58c;
extern unsigned char DAT_00b0d590;
extern unsigned char DAT_00b0d5d4;
extern unsigned char DAT_00b0d5d8;
extern unsigned char DAT_00b0d5dc;
extern unsigned char DAT_00b0d5e0;
extern unsigned char DAT_00b0d5e4;
extern unsigned char DAT_00b0d5e8;
extern unsigned char DAT_00b0d5ec;
extern unsigned char DAT_00b0d5f0;
extern unsigned char DAT_00b0d5f4;
extern unsigned char DAT_00b0d5f8;
extern unsigned char DAT_00b0d5fc;
extern unsigned char DAT_00b0d604;
extern unsigned char DAT_00b0d608;
extern unsigned char DAT_00b0d60c;
extern unsigned char DAT_00b0d610;
extern unsigned char DAT_00b0d614;
extern unsigned char DAT_00b0d618;
extern unsigned char DAT_00b0d61c;
extern unsigned char DAT_00b0d620;
extern unsigned char DAT_00b0d67c;
extern unsigned char DAT_00b0d680;
extern unsigned char DAT_00b43ca8;
extern unsigned char DAT_00b4b3f0;
extern unsigned char DAT_00b4b3f4;
extern unsigned char DAT_00b4b3f8;
extern unsigned char DAT_00b4b3fc;
extern unsigned char DAT_00b4b400;
extern unsigned char DAT_00b4b404;
extern unsigned char DAT_00b4bc5d;
extern unsigned char DAT_00b4bc90;
extern unsigned char DAT_00b4bcf8;
extern unsigned char DAT_00b4bd04;
extern unsigned char DAT_00b4bd10;
extern unsigned char DAT_00b4bd1c;
extern unsigned char DAT_00b4bd28;
extern unsigned char DAT_00b4bd34;
extern unsigned char DAT_00b4bd40[];
extern unsigned char DAT_00b4bd4c;
extern unsigned char PTR_DAT_00b0d624;
extern unsigned char PTR_DAT_00b0d628;

/* mac: cSTETerrain::GetEdgeSharedWithNeighboringCity (mac 004df338, fp) */












/* mac: cSTETerrain::DoMessage (mac 004ebef0, const) */



/* mac: cSTETerrain::ReadTuningParameters (mac 004e58b6, const) */
#pragma code_seg(".text$0074B6A0")
struct V_0074b6a0_0074B6A0 {
  virtual int v0(); virtual int v1(); virtual int s2(); virtual int v3(); virtual int v4();
  virtual int v5(); virtual int v6(); virtual int *s7(); virtual int v8(); virtual int s9(uint);
};
struct RM_0074b6a0_0074B6A0 {
  virtual int v0(); virtual int v1(); virtual int vfn_0x8();
  virtual char vfn_0xc(int *, uint, V_0074b6a0_0074B6A0 **, int, int);
};
struct TC_005f4620_1_0074B6A0 { void FUN_005f4620(int); };
#define F_0074B6A0(x) (*(float *)&(x))
#define R_0074B6A0 (*(float **)DAT_00b4bd40)
void ReadTuningParameters_0074B6A0()
{
  char c1;
  char b;
  V_0074b6a0_0074B6A0 *iface;
  int loc_c [3];
  int *pi2;
  int i3;

  loc_c[0] = 0x6534284a;
  loc_c[1] = 0x88cd66e9;
  loc_c[2] = 1;
  c1 = (*(RM_0074b6a0_0074B6A0 **)&DAT_00b43ca8)->vfn_0xc(loc_c,0xa52160f5,&iface,0,0);
  if (c1 != '\0') {
    pi2 = iface->s7();
    FUN_005ff510(pi2,0x89a312c2,&DAT_00b4bc90);
    FUN_0074b460();
    FUN_005ffcc0(pi2,0x48cd7b20,&DAT_00b4bcf8);
    FUN_005fd4f0(pi2,0x48cd7b26,&DAT_00b0d5dc);
    FUN_005fd4f0(pi2,0x48cd7b27,&DAT_00b0d5e0);
    FUN_005fd4f0(pi2,0x48cd7b21,&DAT_00b4b404);
    if (F_0074B6A0(DAT_00b4b404) < F_0074B6A0(DAT_00b0d5e0)) {
      *(int *)&DAT_00b4b404 = *(int *)&DAT_00b0d5e0;
    }
    FUN_005fd4f0(pi2,0x48cd7b2a,&DAT_00b0d5e4);
    if (F_0074B6A0(DAT_00b0d5e4) < F_0074B6A0(DAT_00b0d5e0)) {
      *(int *)&DAT_00b0d5e4 = *(int *)&DAT_00b0d5e0;
    }
    FUN_005ffcc0(pi2,0x48cd7b22,&DAT_00b4bd04);
    FUN_005ffcc0(pi2,0x48cd7b23,&DAT_00b4bd10);
    FUN_005ffcc0(pi2,0x48cd7b24,&DAT_00b4bd1c);
    FUN_005ffcc0(pi2,0x48cd7b25,&DAT_00b4bd28);
    FUN_005fd4f0(pi2,0x48cd7b28,&DAT_00b0d5e8);
    FUN_005fd4f0(pi2,0x48cd7b30,&DAT_00b4b400);
    FUN_005fd4f0(pi2,0x48cd7b31,&DAT_00b4b3fc);
    FUN_005fd480(pi2,0x48cd7b40,&DAT_00b4b3f8);
    FUN_005fd480(pi2,0x48cd7b41,&DAT_00b4b3f4);
    FUN_005fd480(pi2,0x48cd7b42,&DAT_00b4b3f0);
    FUN_005ffcc0(pi2,0x48cd7b43,&DAT_00b4bd34);
    FUN_005fd480(pi2,0x48cd7b50,&DAT_00b0d5f0);
    FUN_005fd4f0(pi2,0x48cd7b51,&DAT_00b0d5f4);
    FUN_005fd4f0(pi2,0x48cd7b52,&DAT_00b0d5fc);
    FUN_005fd4f0(pi2,0x48cd7b53,&DAT_00b0d5f8);
    FUN_005fd480(pi2,0x48cd7b54,&DAT_00b0d604);
    FUN_005fd4f0(pi2,0x69ac5640,&DAT_00b0d5d4);
    FUN_005fd4f0(pi2,0x69ac5641,&DAT_00b0d5d8);
    FUN_005fd480(pi2,0x48cd7b60,&DAT_00b0d60c);
    FUN_005fd480(pi2,0x48cd7b64,&DAT_00b0d610);
    FUN_005fd4f0(pi2,0x48cd7b65,&DAT_00b0d620);
    FUN_005fd4f0(pi2,0x48cd7b61,&DAT_00b0d614);
    F_0074B6A0(DAT_00b0d614) = F_0074B6A0(DAT_00b0d614) * 6.0f;
    FUN_005fd4f0(pi2,0x48cd7b62,&DAT_00b0d618);
    FUN_005fd4f0(pi2,0x48cd7b63,&DAT_00b0d61c);
    FUN_005fd4f0(pi2,0x48cd7b70,&DAT_00b0d57c);
    FUN_005fd4f0(pi2,0x48cd7b71,&DAT_00b0d580);
    FUN_005fd4f0(pi2,0x48cd7b72,&DAT_00b0d584);
    FUN_005fd4f0(pi2,0x48cd7b73,&DAT_00b0d588);
    FUN_005fd3c0(pi2,0xa9c283d0,&DAT_00b0d58c);
    FUN_005fd4f0(pi2,0xa9c283d1,&DAT_00b0d590);
    FUN_005fd3c0(pi2,0x48cd7b80,&b);
    DAT_00b4bc5d = b != '\0';
    FUN_005fd3c0(pi2,0x48cd7b81,&b);
    DAT_00b0d608 = b != '\0';
    FUN_005ffcc0(pi2,0x48cd7ba0,&DAT_00b4bd40);
    R_0074B6A0[0] = R_0074B6A0[0] * 0.017453293005625408;
    R_0074B6A0[1] = R_0074B6A0[1] * 0.017453293005625408;
    R_0074B6A0[2] = R_0074B6A0[2] * 0.017453293005625408;
    R_0074B6A0[3] = R_0074B6A0[3] * 0.017453293005625408;
    R_0074B6A0[4] = R_0074B6A0[4] * 0.017453293005625408;
    FUN_005fd480(pi2,0x89861864,&PTR_DAT_00b0d624);
    *(uint *)&PTR_DAT_00b0d628 = *(uint *)&PTR_DAT_00b0d624 / 0x14;
    FUN_005ff510(pi2,0x48cd7bf1,&DAT_00b4bd4c);
    FUN_005fd480(pi2,0x48cd7bf3,&DAT_00b0d5ec);
    i3 = ((V_0074b6a0_0074B6A0 *)pi2)->s9(0x48cd7c00);
    if (i3 != 0) {
      ((TC_005f4620_1_0074B6A0 *)0xb4bd64)->FUN_005f4620(i3);
    }
    FUN_005fd480(pi2,0x48cd7c01,&DAT_00b0d67c);
    FUN_005fd4f0(pi2,0x48cd7c02,&DAT_00b0d680);
    iface->s2();
  }
  return;
}






/* mac: cSTESelectedTerrainArea::Init (mac 004ed6d0, fp) */






/* mac: cSTETerrainView3D::ReadPlumbingTuningData (mac 004f2940, const) */







