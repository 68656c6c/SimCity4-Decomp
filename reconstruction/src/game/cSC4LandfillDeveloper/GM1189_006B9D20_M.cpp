//@@block 006B9D20
typedef unsigned char undefined;
int __fastcall FUN_006b9d20(int *arg1);
int FUN_005e5620(...);
extern undefined PTR_FUN_00ab1554;
extern undefined PTR_FUN_00ab156c;
extern undefined PTR_FUN_00ab157c;
























































































struct L6b9d20 { void Dtor(); };
struct V6b9d20 { virtual void vfn_0x0(); virtual void F4(); virtual void F8(); virtual void Fc(); virtual void F10(); };
#pragma code_seg(".text$006B9D20")
int __fastcall FUN_006b9d20(int *arg1)
{
  int i1;
  
  if (1 < arg1[4]) {
    i1 = arg1[4] + -1;
    arg1[4] = i1;
    return i1;
  }
  ((V6b9d20 *)arg1)->F10();
  *arg1 = (int)&PTR_FUN_00ab157c;
  arg1[1] = (int)&PTR_FUN_00ab156c;
  arg1[2] = (int)&PTR_FUN_00ab1554;
  ((L6b9d20 *)(arg1 + 0xc))->Dtor();
  FUN_005e5620(arg1);
  return 0;
}




















































