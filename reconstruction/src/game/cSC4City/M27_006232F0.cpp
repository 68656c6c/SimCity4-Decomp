typedef unsigned char undefined; typedef unsigned char undefined1;
typedef unsigned int undefined4;
typedef double float10;
undefined1  FUN_006232f0();
undefined4 __fastcall FUN_00623b70(int arg1);
float10 __fastcall FUN_00623b90(int arg1);
void __fastcall FUN_00624f70(int arg1);
void __fastcall FUN_0062be40(int *arg1);
void __fastcall FUN_0062bf20(int *arg1);
void  FUN_0062c590(int arg1, int arg2);
int FUN_0090cf63(...);
extern undefined DAT_00b452a8;

#pragma code_seg(".text$006232F0")
undefined1  FUN_006232f0()
{
  if (DAT_00b452a8 != '\0') {
    DAT_00b452a8 = '\0';
  }
  return 1;
}

#pragma code_seg(".text$00623B70")
undefined4 __fastcall FUN_00623b70(int arg1)
{
  return *(undefined4 *)(arg1 + 0x200);
}

#pragma code_seg(".text$00623B90")
float10 __fastcall FUN_00623b90(int arg1)
{
  return (float10)*(float *)(arg1 + 0x204);
}

#pragma code_seg(".text$00624F70")
void __fastcall FUN_00624f70(int arg1)
{
  if (*(int *)(arg1 + 0xa0) != 0) {
    FUN_0090cf63(*(int *)(arg1 + 0xa0));
  }
  if (*(int *)(arg1 + 0x6c) != 0) {
    FUN_0090cf63(*(int *)(arg1 + 0x6c));
  }
  if (*(int *)(arg1 + 0x60) != 0) {
    FUN_0090cf63(*(int *)(arg1 + 0x60));
  }
  if (*(int *)(arg1 + 0x54) != 0) {
    FUN_0090cf63(*(int *)(arg1 + 0x54));
  }
  if (*(int *)(arg1 + 0x28) != 0) {
    FUN_0090cf63(*(int *)(arg1 + 0x28));
  }
  return;
}

#pragma code_seg(".text$0062BE40")
void __fastcall FUN_0062be40(int *arg1)
{
  int i1;
  int i2;
  
  i1 = arg1[1];
  for (i2 = *arg1; i2 != i1; i2 = i2 + 0x28) {
    if (*(int *)(i2 + 0x1c) != 0) {
      FUN_0090cf63(*(int *)(i2 + 0x1c));
    }
  }
  if (*arg1 != 0) {
    FUN_0090cf63(*arg1);
  }
  return;
}

#pragma code_seg(".text$0062BF20")
void __fastcall FUN_0062bf20(int *arg1)
{
  int i1;
  int i2;
  
  i1 = arg1[1];
  for (i2 = *arg1; i2 != i1; i2 = i2 + 0x50) {
    if (*(int *)(i2 + 0x44) != 0) {
      FUN_0090cf63(*(int *)(i2 + 0x44));
    }
  }
  if (*arg1 != 0) {
    FUN_0090cf63(*arg1);
  }
  return;
}

#pragma code_seg(".text$0062C590")
void  FUN_0062c590(int arg1, int arg2)
{
  int i1;
  int i2;
  
  for (; arg1 != arg2; arg1 = arg1 + 0x28) {
    i1 = *(int *)(arg1 + 0x20);
    for (i2 = *(int *)(arg1 + 0x1c); i2 != i1; i2 = i2 + 0x50) {
      if (*(int *)(i2 + 0x44) != 0) {
        FUN_0090cf63(*(int *)(i2 + 0x44));
      }
    }
    if (*(int *)(arg1 + 0x1c) != 0) {
      FUN_0090cf63(*(int *)(arg1 + 0x1c));
    }
  }
  return;
}
#pragma code_seg()
