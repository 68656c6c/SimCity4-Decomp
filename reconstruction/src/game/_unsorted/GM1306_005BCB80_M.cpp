//@@block 005BCB80
typedef unsigned char byte;
int FUN_005e5620(...);

























struct gm1306B_A { int x; };
struct gm1306B_Base { ~gm1306B_Base(); };
struct gm1306B_D : gm1306B_A, gm1306B_Base { };
#pragma code_seg(".text$005BCB80")
gm1306B_D * __fastcall FUN_005bcb80(gm1306B_D *arg1, int _edx, byte arg2)
{
  gm1306B_Base *b = arg1;
  b->~gm1306B_Base();
  if ((arg2 & 1) != 0) {
    FUN_005e5620(arg1);
  }
  return arg1;
}







































































































