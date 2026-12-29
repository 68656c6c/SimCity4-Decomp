//@@block 004731A0
typedef unsigned char byte;
int FUN_005e5620(...);































struct R_004731A0 { virtual void v0(); virtual void v1(); virtual void Release(); };
struct H_004731A0 { R_004731A0 *p; H_004731A0 *Dtor(byte arg2); };
#pragma code_seg(".text$004731A0")
H_004731A0 *H_004731A0::Dtor(byte arg2)
{
  if (p != 0) {
    p->Release();
  }
  if ((arg2 & 1) != 0) {
    FUN_005e5620(this);
  }
  return this;
}










































