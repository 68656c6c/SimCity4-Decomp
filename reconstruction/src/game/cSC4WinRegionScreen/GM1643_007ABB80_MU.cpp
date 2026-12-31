#include "gzcom.h"
struct Ref7AB_007ABB80 {
  cIGZUnknown *p;
  Ref7AB_007ABB80 &operator=(const Ref7AB_007ABB80 &o)
  {
    if (&o != this) {
      cIGZUnknown *np = o.p;
      cIGZUnknown *old = p;
      if (np != old) {
        if (np) np->AddRef();
        p = np;
        if (old) old->Release();
      }
    }
    return *this;
  }
  void Reset()
  {
    if (p) {
      cIGZUnknown *old = p;
      p = 0;
      old->Release();
    }
  }
};
struct Opt7AB_007ABB80 {
    virtual void f0_007ABB80f0_007ABB800(); virtual void f0_007ABB80f0_007ABB801(); virtual void f0_007ABB80f0_007ABB802(); virtual void f0_007ABB80f0_007ABB803();
    virtual void f0_007ABB80f0_007ABB804(); virtual void f0_007ABB80b0(); virtual void f0_007ABB80b1(); virtual void f0_007ABB80b2();
    virtual void f0_007ABB80b3(); virtual void f0_007ABB80b4(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void f2();
    virtual void f3(); virtual void f4();
    virtual int GetDetail(); };   // 0x48
struct Pref7AB_007ABB80 {
    virtual void f0_007ABB800(); virtual void f0_007ABB801(); virtual void f0_007ABB802(); virtual void f0_007ABB803();
    virtual void f0_007ABB804(); virtual void vfn_0x14(); virtual void f2(); virtual void f3();
    virtual Opt7AB_007ABB80 *GetOptions(); };    // 0x20
struct App7AB_007ABB80 {
    virtual void f0_007ABB80f0_007ABB800(); virtual void f0_007ABB80f0_007ABB801(); virtual void f0_007ABB80f0_007ABB802(); virtual void f0_007ABB80f0_007ABB803();
    virtual void f0_007ABB80f0_007ABB804(); virtual void f0_007ABB80b0(); virtual void f0_007ABB80b1(); virtual void f0_007ABB80b2();
    virtual void f0_007ABB80b3(); virtual void f0_007ABB80b4(); virtual void f1f10(); virtual void f1f11();
    virtual void f1f12(); virtual void f1f13(); virtual void f1f14(); virtual void f1b0();
    virtual void f1b1(); virtual void f1b2(); virtual void f1b3(); virtual void f1b4();
    virtual void f2f20(); virtual void f2f21(); virtual void f2f22(); virtual void f2f23();
    virtual void f2f24(); virtual void f2b0(); virtual void f2b1(); virtual void f2b2();
    virtual void f2b3(); virtual void f2b4(); virtual void f3(); virtual void f4();
    virtual void vfn_0x80(); virtual void vfn_0x84();
    virtual Pref7AB_007ABB80 *GetPrefs(); }; // 0x88
extern App7AB_007ABB80 *DAT_00b43c94_007ABB80;
struct Pair7AB_007ABB80 { Ref7AB_007ABB80 a, b; };
struct Item7AB_007ABB80 {
  char unknown_0x00[0x18];
  unsigned char idx;   // +0x18
  Ref7AB_007ABB80 r1c;          // +0x1c
  Ref7AB_007ABB80 r20;          // +0x20
  Ref7AB_007ABB80 r24;          // +0x24
  Ref7AB_007ABB80 r28;          // +0x28
};
struct C7ABB80_007ABB80 {
  char unknown_0x00[0x124];
  Pair7AB_007ABB80 lo[3];       // +0x124
  Pair7AB_007ABB80 hi[3];       // +0x13c
  void FUN_007abb80(Item7AB_007ABB80 *it);
};

#pragma code_seg(".text$007ABB80")
void C7ABB80_007ABB80::FUN_007abb80(Item7AB_007ABB80 *it)
{
  switch (DAT_00b43c94_007ABB80->GetPrefs()->GetOptions()->GetDetail()) {
  case 0:
    it->r1c = lo[it->idx].a;
    it->r20 = lo[it->idx].b;
    break;
  case 1:
    it->r1c = hi[it->idx].a;
    it->r20 = hi[it->idx].b;
    break;
  default:
    it->r1c = lo[it->idx].a;
    it->r20 = lo[it->idx].b;
    break;
  }
  it->r24.Reset();
  it->r28.Reset();
}
#pragma code_seg()




