typedef unsigned char undefined1;
typedef unsigned int undefined4;
void  FUN_007cf620(int *arg1, int *arg2);
undefined1 __fastcall FUN_007d2a10(int arg1);
void  FUN_007d2a50(undefined4 *arg1, undefined4 *arg2, undefined4 *arg3);
int FUN_0090cf63(...);

#pragma code_seg(".text$007CF620")
void  FUN_007cf620(int *arg1, int *arg2)
{
  for (; arg1 != arg2; arg1 = arg1 + 9) {
    if (arg1[6] != 0) {
      FUN_0090cf63(arg1[6]);
    }
    if (arg1[3] != 0) {
      FUN_0090cf63(arg1[3]);
    }
    if (*arg1 != 0) {
      FUN_0090cf63(*arg1);
    }
  }
  return;
}

#pragma code_seg(".text$007D2A10")
undefined1 __fastcall FUN_007d2a10(int arg1)
{
  return *(undefined1 *)(arg1 + 0x90);
}

#pragma code_seg(".text$007D2A50")
void  FUN_007d2a50(undefined4 *arg1, undefined4 *arg2, undefined4 *arg3)
{
  for (; arg1 != arg2; arg1 = arg1 + 4) {
    *arg1 = *arg3;
    arg1[1] = arg3[1];
    arg1[2] = arg3[2];
    arg1[3] = arg3[3];
  }
  return;
}
#pragma code_seg()
