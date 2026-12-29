typedef unsigned char undefined1;
typedef unsigned int undefined4;
typedef double float10;
void __fastcall FUN_007d4f80(int arg1, int _edx, int arg2, undefined4 *arg3);
void __fastcall FUN_007d5bb0(int arg1);
float10 __fastcall FUN_007d6670(int arg1);
undefined1 __fastcall FUN_007d6680(int arg1);
void __fastcall FUN_007d6b20(int arg1, int _edx, undefined4 *arg2);
void __fastcall FUN_007d6b50(int arg1, int _edx, undefined4 *arg2);
int FUN_0090cf63(...);

#pragma code_seg(".text$007D4F80")
void __fastcall FUN_007d4f80(int arg1, int _edx, int arg2, undefined4 *arg3)
{
  undefined4 *pu1;
  
  pu1 = (undefined4 *)(arg2 * 0x10 + *(int *)(arg1 + 0x54));
  *pu1 = *arg3;
  pu1[1] = arg3[1];
  pu1[2] = arg3[2];
  pu1[3] = arg3[3];
  return;
}

#pragma code_seg(".text$007D5BB0")
void __fastcall FUN_007d5bb0(int arg1)
{
  if (*(int *)(arg1 + 0x1ec) != 0) {
    FUN_0090cf63(*(int *)(arg1 + 0x1ec));
  }
  if (*(int *)(arg1 + 300) != 0) {
    FUN_0090cf63(*(int *)(arg1 + 300));
  }
  if (*(int *)(arg1 + 0xe0) != 0) {
    FUN_0090cf63(*(int *)(arg1 + 0xe0));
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
  return;
}

#pragma code_seg(".text$007D6670")
float10 __fastcall FUN_007d6670(int arg1)
{
  return (float10)*(float *)(arg1 + 0x1c);
}

#pragma code_seg(".text$007D6680")
undefined1 __fastcall FUN_007d6680(int arg1)
{
  return *(undefined1 *)(arg1 + 0x24);
}

#pragma code_seg(".text$007D6B20")
void __fastcall FUN_007d6b20(int arg1, int _edx, undefined4 *arg2)
{
  *arg2 = *(undefined4 *)(arg1 + 0x8c);
  arg2[1] = *(undefined4 *)(arg1 + 0x90);
  arg2[2] = *(undefined4 *)(arg1 + 0x94);
  return;
}

#pragma code_seg(".text$007D6B50")
void __fastcall FUN_007d6b50(int arg1, int _edx, undefined4 *arg2)
{
  *arg2 = *(undefined4 *)(arg1 + 100);
  arg2[1] = *(undefined4 *)(arg1 + 0x68);
  arg2[2] = *(undefined4 *)(arg1 + 0x6c);
  return;
}
#pragma code_seg()
