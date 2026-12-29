//@@block 0074F800
typedef unsigned int undefined4;
int FUN_00749f50(...);
int FUN_0090cf63(...);






































































struct T0074F800 { void Erase(int arg1); };
#pragma code_seg(".text$0074F800")
void T0074F800::Erase(int arg1)
{
  int i1;
  int i2;

  i2 = arg1;
  while (i2 != 0) {
    Erase(*(int *)(i2 + 0xc));
    i1 = *(int *)(i2 + 8);
    FUN_00749f50(*(undefined4 *)(i2 + 0x2c),*(undefined4 *)(i2 + 0x30),&arg1);
    if (*(int *)(i2 + 0x2c) != 0) {
      FUN_0090cf63(*(int *)(i2 + 0x2c));
    }
    if (*(int *)(i2 + 0x20) != 0) {
      FUN_0090cf63(*(int *)(i2 + 0x20));
    }
    FUN_0090cf63(i2);
    i2 = i1;
  }
  return;
}







































