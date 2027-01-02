#include "SC4MessageIDs.h"
typedef unsigned int uint;
extern "C" unsigned int strlen(const char*);
#pragma intrinsic(strlen)
struct Base { char* b; char* e; char* c; void FUN_00407fa0(const char*,const char*,char*); };
struct Str { void** vt; Base base; int n; Str* FUN_00408480(const char*); };
struct Svc { char x[0x1c]; void FUN_00949ade(); };
struct Tm { char x[0x18]; void FUN_008905c4(); };
struct Mf8 { virtual void vfn_0x00(); virtual void f1(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void f5(void*,uint); };
struct Cb0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void f6(uint,const char*,int); };
struct Sv { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void f3(Svc*);
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void f9(Svc*); };
struct Cac { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void f3(uint,Str*); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void f7(void*,uint); };
struct C94 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50();
    virtual char f21(); };
extern Mf8* DAT_00b43ccc;
extern Cb0* DAT_00b43cb0;
extern Cac* DAT_00b43cac;
extern C94* DAT_00b43c94;
extern const char* PTR_DAT_00b0d458;
extern const char* PTR_DAT_00b0d45c;
extern void* PTR_FUN_00a80810[];
Sv* FUN_008793ec();
void RZSTLFree(void *block);
struct Sim {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
  virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
  virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
  virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
  virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
  virtual void f28(int);
  char a[4]; Svc m8; char m24[8]; char m2c; char b[7]; int m34; char c[4]; int m3c; char d[8];
  Tm m48; Tm m60; char e[0x80]; Mf8* mf8; char f[0x18]; int m114[33]; char g[0x18]; int m1b0[11];
  void ReadSimulatorTunableValues_007025B0();
  void FUN_00702430(int);
  char Init();
};
#pragma code_seg(".text$00703250")
char Sim::Init()
{
  if (m2c == 0) {
    Sv* sv;
    Cac* cac;
    m2c = 1;
    m34 = 1;
    m8.FUN_00949ade();
    ReadSimulatorTunableValues_007025B0();
    if (mf8 == 0) {
      mf8 = DAT_00b43ccc;
      mf8->f1();
      mf8->f5(m24,kSC4MessagePostCityInit);
      mf8->f5(m24,0x8bac4b43);
    }
    if (DAT_00b43cb0) DAT_00b43cb0->f6(0x8bac4b43,"GetSimulationDate",0);
    {
      int* d = m1b0;
      int* s = m114;
      int n = 11;
      do {
        *d = *s;
        s += 3;
        d++;
      } while (--n);
    }
    if (m3c == 3) f28(0);
    else FUN_00702430(m3c);
    m48.FUN_008905c4();
    m60.FUN_008905c4();
    sv = FUN_008793ec();
    sv->f3(&m8);
    sv->f9(&m8);
    cac = DAT_00b43cac;
    if (cac) {
      Str s;
      char tmp;
      const char* name = PTR_DAT_00b0d458;
      s.base.b = 0;
      s.base.e = 0;
      s.base.c = 0;
      s.base.FUN_00407fa0(name,name + strlen(name),&tmp);
      s.vt = PTR_FUN_00a80810;
      s.n = 0;
      cac->f3(0xac07e24,&s);
      s.vt = PTR_FUN_00a80810;
      if (s.base.b) RZSTLFree(s.base.b);
      cac->f7(m24,0xac07e24);
      if (DAT_00b43c94->f21()) {
        cac->f3(0x8a78beff,s.FUN_00408480(PTR_DAT_00b0d45c));
        s.vt = PTR_FUN_00a80810;
        if (s.base.b) RZSTLFree(s.base.b);
        cac->f7(m24,0x8a78beff);
      }
      return 1;
    }
    return 1;
  }
  return 1;
}
#pragma code_seg()





