//@@block 006AE4D0
typedef unsigned int uint;
int FUN_005fd450(...);
















#pragma code_seg(".text$006AE4D0")
struct AE_Occ { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual int vfn_0x18(); virtual uint vfn_0x1c(); };
struct AE_B { virtual void e0(); virtual void e1(); virtual void e2(); virtual void e3(); virtual void e4(); virtual void e5(); virtual void e6(); virtual void e7(); virtual void e8(); virtual void e9(); virtual void e10(); virtual void e11(); virtual void e12(); virtual void e13(); virtual void e14(); virtual void e15(); virtual void e16(); virtual void e17(); virtual void e18(); virtual void e19(); virtual void e20(); virtual void e21(); virtual void e22(); virtual void e23(); virtual void e24(); virtual void e25(); virtual void e26(); virtual void e27(); virtual void e28(); virtual void e29(); virtual void e30(); virtual void e31(); virtual void e32(); virtual void e33(); virtual void e34(); virtual int V35(); };
struct AE_M { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual AE_B *V14(AE_Occ *o); };
struct AE_S { char pad_0xad[0x54]; AE_M *m; char pad_0x58[0x84 - 0x58]; float k; unsigned char F(AE_Occ *o); };
#pragma code_seg(".text$006AE4D0")
unsigned char AE_S::F(AE_Occ *arg2)
{
  float loc_4 = 1.0f;
  int loc_8 = 0;
  uint t = arg2->vfn_0x1c();
  if (t == 0x278128a0 || t == 0xa823821e) {
    AE_B *b = m->V14(arg2);
    if (b != 0 && b->V35() == 4)
      loc_4 = k;
  }
  else if (t != 0x74758926) {
    return 0;
  }
  ((char (__cdecl *)(int, uint, int *))FUN_005fd450)(arg2->vfn_0x18(), 0x29244db5, &loc_8);
  float f = (float)loc_8 * loc_4 + 12582912.0f;
  int r = *(int *)&f + (int)0xb4c00000;
  if (r > 0xff) r = 0xff;
  else if (r < 0) r = 0;
  return r;
}



































































































































































