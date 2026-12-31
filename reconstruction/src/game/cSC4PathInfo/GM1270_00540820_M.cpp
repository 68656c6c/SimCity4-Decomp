//@@block 00540820
#include "RZNodePool.h"
extern cPoolPages DAT_00b09fec;
extern char PTR_FUN_00a99e70[], PTR_FUN_00a99e38[];
void FUN_0090cf63(void *);
struct __declspec(novtable) G319I { virtual void i0() = 0; };
struct G319H { ~G319H(); virtual void h0(); char pad_0xad[0x14]; };
struct G319BV { void *s; int f, e; __forceinline ~G319BV() { void *b = s; if (b) FUN_0090cf63(b); } };
struct G319Q { int a; G319BV b; int n; void F584660(); __forceinline ~G319Q() { F584660(); } };
struct G319X : G319I, G319H {
  G319Q q;
  int rest[0x16 - 0xb];
  virtual void i0();
  virtual void h0();
  virtual ~G319X() {}
  void *Del(unsigned f);
};
#pragma code_seg(".text$00540820")
void *G319X::Del(unsigned f)
{
    this->G319X::~G319X();
    if (f & 1) {
        FreePoolBlock<0x1000, 0x40000033>(DAT_00b09fec, this);
    }
    return this;
}
#pragma code_seg()










