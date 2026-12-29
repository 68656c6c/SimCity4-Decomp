//@@block 007ABB80
// rewrite gm1496: pick texture pair for an item by detail mode
struct IRef7AB_007ABB80 { virtual void f0_007ABB80(); virtual void AddRef(); virtual void Release(); };
struct Ref7AB_007ABB80 {
  IRef7AB_007ABB80 *p;
  Ref7AB_007ABB80 &operator=(const Ref7AB_007ABB80 &o)
  {
    if (&o != this) {
      IRef7AB_007ABB80 *np = o.p;
      IRef7AB_007ABB80 *old = p;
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
      IRef7AB_007ABB80 *old = p;
      p = 0;
      old->Release();
    }
  }
};
#define P1_007ABB80(a) virtual void a();
#define P5_007ABB80(a) P1_007ABB80(a##0) P1_007ABB80(a##1) P1_007ABB80(a##2) P1_007ABB80(a##3) P1_007ABB80(a##4)
#define P10_007ABB80(a) P5_007ABB80(a##a) P5_007ABB80(a##b)
struct Opt7AB_007ABB80 { P10_007ABB80(f0_007ABB80) P5_007ABB80(f1) P1_007ABB80(f2) P1_007ABB80(f3) P1_007ABB80(f4) virtual int GetDetail(); };   // 0x48
struct Pref7AB_007ABB80 { P5_007ABB80(f0_007ABB80) P1_007ABB80(f1) P1_007ABB80(f2) P1_007ABB80(f3) virtual Opt7AB_007ABB80 *GetOptions(); };    // 0x20
struct App7AB_007ABB80 { P10_007ABB80(f0_007ABB80) P10_007ABB80(f1) P10_007ABB80(f2) P1_007ABB80(f3) P1_007ABB80(f4) P1_007ABB80(f5) P1_007ABB80(f6) virtual Pref7AB_007ABB80 *GetPrefs(); }; // 0x88
extern App7AB_007ABB80 *DAT_00b43c94_007ABB80;
struct Pair7AB_007ABB80 { Ref7AB_007ABB80 a, b; };
struct Item7AB_007ABB80 {
  char pad_0xad[0x18];
  unsigned char idx;   // +0x18
  Ref7AB_007ABB80 r1c;          // +0x1c
  Ref7AB_007ABB80 r20;          // +0x20
  Ref7AB_007ABB80 r24;          // +0x24
  Ref7AB_007ABB80 r28;          // +0x28
};
struct C7ABB80_007ABB80 {
  char pad_0xad[0x124];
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




