typedef unsigned char byte;

























struct gm1306B_A { int x; };
struct gm1306B_Base { ~gm1306B_Base(); };
struct gm1306B_D : gm1306B_A, gm1306B_Base { gm1306B_D *FUN_005bcb80(byte arg2); };
#pragma code_seg(".text$005BCB80")
gm1306B_D *gm1306B_D::FUN_005bcb80(byte arg2)
{
  gm1306B_Base *b = this;
  b->~gm1306B_Base();
  if ((arg2 & 1) != 0) {
    operator delete(this);
  }
  return this;
}







































































































