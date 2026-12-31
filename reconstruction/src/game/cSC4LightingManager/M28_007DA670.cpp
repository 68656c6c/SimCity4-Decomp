typedef unsigned char byte;
unsigned int __fastcall FUN_007da670(unsigned int arg1, int _edx, byte arg2);
int __fastcall FUN_007dde20(int arg1);
int __fastcall FUN_007dde40(int arg1);
void __fastcall FUN_007dde80(int arg1, int _edx, int arg2, unsigned int arg3);
unsigned int __fastcall FUN_007ddee0(int arg1, int _edx, int arg2);
double __fastcall FUN_007ddf00(int arg1, int _edx, int arg2);
unsigned int __fastcall FUN_007ddf40(int arg1, int _edx, int arg2);
unsigned int __fastcall FUN_007ddf60(int arg1, int _edx, int arg2);
int FUN_007da400(...);

#pragma code_seg(".text$007DA670")
unsigned int __fastcall FUN_007da670(unsigned int arg1, int _edx, byte arg2)
{
  FUN_007da400();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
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
void __fastcall FUN_007dde80(int arg1, int _edx, int arg2, unsigned int arg3)
{
  *(unsigned int *)(*(int *)(arg1 + 0x18) + 0x1c + arg2 * 0x28) = arg3;
  return;
}

#pragma code_seg(".text$007DDEE0")
unsigned int __fastcall FUN_007ddee0(int arg1, int _edx, int arg2)
{
  return *(unsigned int *)(*(int *)(arg1 + 0x18) + 0x1c + arg2 * 0x28);
}

#pragma code_seg(".text$007DDF00")
double __fastcall FUN_007ddf00(int arg1, int _edx, int arg2)
{
  return (double)*(float *)(*(int *)(arg1 + 0x24) + 0x1c + arg2 * 0x28);
}

#pragma code_seg(".text$007DDF40")
unsigned int __fastcall FUN_007ddf40(int arg1, int _edx, int arg2)
{
  return *(unsigned int *)(*(int *)(arg1 + 0x18) + 4 + arg2 * 0x28);
}

#pragma code_seg(".text$007DDF60")
unsigned int __fastcall FUN_007ddf60(int arg1, int _edx, int arg2)
{
  return *(unsigned int *)(*(int *)(arg1 + 0x24) + 4 + arg2 * 0x28);
}
#pragma code_seg()
