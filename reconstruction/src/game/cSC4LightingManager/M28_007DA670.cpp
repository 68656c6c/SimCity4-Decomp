typedef unsigned char byte;
typedef unsigned int undefined4;
typedef double float10;
undefined4 __fastcall FUN_007da670(undefined4 arg1, int _edx, byte arg2);
int __fastcall FUN_007dde20(int arg1);
int __fastcall FUN_007dde40(int arg1);
void __fastcall FUN_007dde80(int arg1, int _edx, int arg2, undefined4 arg3);
undefined4 __fastcall FUN_007ddee0(int arg1, int _edx, int arg2);
float10 __fastcall FUN_007ddf00(int arg1, int _edx, int arg2);
undefined4 __fastcall FUN_007ddf40(int arg1, int _edx, int arg2);
undefined4 __fastcall FUN_007ddf60(int arg1, int _edx, int arg2);
int FUN_005e5620(...);
int FUN_007da400(...);

#pragma code_seg(".text$007DA670")
undefined4 __fastcall FUN_007da670(undefined4 arg1, int _edx, byte arg2)
{
  FUN_007da400();
  if ((arg2 & 1) != 0) {
    FUN_005e5620(arg1);
  }
  return arg1;
}

#pragma code_seg(".text$007DDE20")
int __fastcall FUN_007dde20(int arg1)
{
  return (*(int *)(arg1 + 0x1c) - *(int *)(arg1 + 0x18)) / 0x28;
}

#pragma code_seg(".text$007DDE40")
int __fastcall FUN_007dde40(int arg1)
{
  return (*(int *)(arg1 + 0x28) - *(int *)(arg1 + 0x24)) / 0x28;
}

#pragma code_seg(".text$007DDE80")
void __fastcall FUN_007dde80(int arg1, int _edx, int arg2, undefined4 arg3)
{
  *(undefined4 *)(*(int *)(arg1 + 0x18) + 0x1c + arg2 * 0x28) = arg3;
  return;
}

#pragma code_seg(".text$007DDEE0")
undefined4 __fastcall FUN_007ddee0(int arg1, int _edx, int arg2)
{
  return *(undefined4 *)(*(int *)(arg1 + 0x18) + 0x1c + arg2 * 0x28);
}

#pragma code_seg(".text$007DDF00")
float10 __fastcall FUN_007ddf00(int arg1, int _edx, int arg2)
{
  return (float10)*(float *)(*(int *)(arg1 + 0x24) + 0x1c + arg2 * 0x28);
}

#pragma code_seg(".text$007DDF40")
undefined4 __fastcall FUN_007ddf40(int arg1, int _edx, int arg2)
{
  return *(undefined4 *)(*(int *)(arg1 + 0x18) + 4 + arg2 * 0x28);
}

#pragma code_seg(".text$007DDF60")
undefined4 __fastcall FUN_007ddf60(int arg1, int _edx, int arg2)
{
  return *(undefined4 *)(*(int *)(arg1 + 0x24) + 4 + arg2 * 0x28);
}
#pragma code_seg()
