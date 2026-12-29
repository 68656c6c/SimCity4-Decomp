// ---- generated vtable types (work/gx/vtypes.py): use these, do not redefine; adjust param/return types only ----
template <class T> struct W_prmw_007DA0A0 { T v; W_prmw_007DA0A0() {} W_prmw_007DA0A0(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_007DA0A0 &operator=(T x) { v = x; return *this; } };
// ---- end generated types ----
//@@block 007DA0A0
struct __declspec(novtable) I0__007DA0A0 { virtual void a0_007DA0A0(); };
struct I1__007DA0A0 { virtual void a1_007DA0A0(); };
extern float g0__007DA0A0;
extern float gA0_, gA1_, gA2__007DA0A0;
extern float gB0_, gB1_, gB2__007DA0A0;
struct P2__007DA0A0 { int a, b; __forceinline P2__007DA0A0() : a(0), b(0) {} };
struct V3__007DA0A0 { float x, y, z; __forceinline V3__007DA0A0() : x(g0__007DA0A0), y(g0__007DA0A0), z(g0__007DA0A0) {} };
struct cSC4LightingManager_007DA0A0 : I0__007DA0A0, I1__007DA0A0 {
  char f8_007DA0A0, f9_007DA0A0; int fc_007DA0A0, f10, f14, f18_007DA0A0; W_prmw_007DA0A0<float> f1c_007DA0A0; int f20; char f24;
  int f28, f2c_007DA0A0, f30, f34, f38, f3c_007DA0A0, f40, f44_007DA0A0, f48_007DA0A0;
  float f4c_007DA0A0, f50, f54, f58, f5c_007DA0A0, f60_007DA0A0, f64_007DA0A0, f68_007DA0A0, f6c_007DA0A0, f70_007DA0A0, f74_007DA0A0, f78_007DA0A0;
  P2__007DA0A0 f7c[2];
  float f8c_007DA0A0, f90_007DA0A0, f94_007DA0A0, f98_007DA0A0, f9c_007DA0A0, fa0_007DA0A0, fa4_007DA0A0, fa8_007DA0A0, fac_007DA0A0, fb0_007DA0A0, fb4_007DA0A0, fb8_007DA0A0, fbc_007DA0A0;
  int fc0_007DA0A0, fc4_007DA0A0, fc8_007DA0A0, pcc, pd0, fd4_007DA0A0;
  W_prmw_007DA0A0<float> fd8_007DA0A0; float fdc_007DA0A0, fe0_007DA0A0;
  V3__007DA0A0 fe4[6]; char pad_0x12c[0x20];
  float f14c_007DA0A0, f150_007DA0A0, f154_007DA0A0, f158_007DA0A0, f15c_007DA0A0, f160;
  int f164;
  float f168_007DA0A0, f16c_007DA0A0, f170_007DA0A0;
  int p174;
  char f178;
  float f17c_007DA0A0, f180_007DA0A0, f184_007DA0A0;
  int f188_007DA0A0, f18c_007DA0A0, f190_007DA0A0, f194_007DA0A0, f198_007DA0A0, f19c_007DA0A0, f1a0_007DA0A0;
  char f1a4_007DA0A0;
  char pad_0x1a5[0x2f];
  char f1d4_007DA0A0;
  virtual void a0_007DA0A0();
  virtual void a1_007DA0A0();
  cSC4LightingManager_007DA0A0();
};
#pragma code_seg(".text$007DA0A0")
cSC4LightingManager_007DA0A0::cSC4LightingManager_007DA0A0()
  : f8_007DA0A0(0), f9_007DA0A0(0), fc_007DA0A0(0), f10(0), f14(0), f18_007DA0A0(0), f1c_007DA0A0(12.0f), f20(0), f24(0),
    f28(0), f2c_007DA0A0(0), f30(0), f34(0), f38(0), f3c_007DA0A0(0), f40(0), f44_007DA0A0(0), f48_007DA0A0(0),
    f4c_007DA0A0(g0__007DA0A0), f50(g0__007DA0A0), f54(g0__007DA0A0), f58(g0__007DA0A0), f5c_007DA0A0(g0__007DA0A0), f60_007DA0A0(g0__007DA0A0), f64_007DA0A0(g0__007DA0A0), f68_007DA0A0(g0__007DA0A0), f6c_007DA0A0(g0__007DA0A0), f70_007DA0A0(g0__007DA0A0), f74_007DA0A0(g0__007DA0A0), f78_007DA0A0(g0__007DA0A0),
    f8c_007DA0A0(gA0_), f90_007DA0A0(gA1_), f94_007DA0A0(gA2__007DA0A0), f98_007DA0A0(gA0_), f9c_007DA0A0(gA1_), fa0_007DA0A0(gA2__007DA0A0),
    fa4_007DA0A0(gB0_), fa8_007DA0A0(gB1_), fac_007DA0A0(gB2__007DA0A0), fb0_007DA0A0(g0__007DA0A0), fb4_007DA0A0(g0__007DA0A0), fb8_007DA0A0(g0__007DA0A0), fbc_007DA0A0(1.0f),
    fc0_007DA0A0(0), fc4_007DA0A0(0), fc8_007DA0A0(0), fd4_007DA0A0(0), fd8_007DA0A0(1.0f), fdc_007DA0A0(-1.0f), fe0_007DA0A0(-1.0f),
    f14c_007DA0A0(g0__007DA0A0), f150_007DA0A0(g0__007DA0A0), f154_007DA0A0(g0__007DA0A0), f158_007DA0A0(g0__007DA0A0), f15c_007DA0A0(g0__007DA0A0), f160(g0__007DA0A0), f164(0),
    f168_007DA0A0(gB0_), f16c_007DA0A0(gB1_), f170_007DA0A0(gB2__007DA0A0), f178(0),
    f17c_007DA0A0(gA0_), f180_007DA0A0(gA1_), f184_007DA0A0(gA2__007DA0A0),
    f188_007DA0A0(0), f18c_007DA0A0(0), f190_007DA0A0(0), f194_007DA0A0(0), f198_007DA0A0(0), f19c_007DA0A0(0), f1a0_007DA0A0(0), f1a4_007DA0A0(0), f1d4_007DA0A0(0)
{
}
#pragma code_seg()


