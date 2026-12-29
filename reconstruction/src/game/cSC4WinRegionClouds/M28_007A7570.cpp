typedef unsigned char undefined1;
typedef unsigned int undefined4;
typedef double float10;
bool __fastcall FUN_007a7570(int *arg1, int _edx, int arg2, int arg3);
void __fastcall FUN_007a98a0(int arg1, int _edx, undefined4 *arg2);
void __fastcall FUN_007a98c0(int arg1, int _edx, undefined1 arg2, undefined1 arg3);
undefined1 __fastcall FUN_007aa2f0(int arg1);
float10 __fastcall FUN_007aa300(int arg1);
int __fastcall FUN_007aa310(int arg1, int _edx, int arg2, int arg3);
void __fastcall FUN_007aa320(int arg1, int _edx, int arg2, int *arg3, int *arg4);
float10 __fastcall FUN_007aa4d0(int arg1);
int FUN_005e55e0(...);
int FUN_005e5620(...);

#pragma code_seg(".text$007A7570")
bool __fastcall FUN_007a7570(int *arg1, int _edx, int arg2, int arg3)
{
  int i1;
  
  if (((*arg1 != 0) && (arg1[1] == arg2)) && (arg1[2] == arg3)) {
    return true;
  }
  FUN_005e5620(*arg1);
  arg1[1] = arg2;
  *arg1 = 0;
  arg1[2] = arg3;
  i1 = FUN_005e55e0(arg2 * arg3 * 4);
  *arg1 = i1;
  return i1 != 0;
}

#pragma code_seg(".text$007A98A0")
void __fastcall FUN_007a98a0(int arg1, int _edx, undefined4 *arg2)
{
  *(undefined4 *)(arg1 + 0xf0) = *arg2;
  *(undefined4 *)(arg1 + 0xf4) = arg2[1];
  return;
}

#pragma code_seg(".text$007A98C0")
void __fastcall FUN_007a98c0(int arg1, int _edx, undefined1 arg2, undefined1 arg3)
{
  *(undefined1 *)(arg1 + 0x110) = arg2;
  *(undefined1 *)(arg1 + 0x111) = arg3;
  return;
}

#pragma code_seg(".text$007AA2F0")
undefined1 __fastcall FUN_007aa2f0(int arg1)
{
  *(undefined1 *)(arg1 + 0x24) = 0;
  return 1;
}

#pragma code_seg(".text$007AA300")
float10 __fastcall FUN_007aa300(int arg1)
{
  return (float10)*(float *)(arg1 + 0x20);
}

#pragma code_seg(".text$007AA310")
int __fastcall FUN_007aa310(int arg1, int _edx, int arg2, int arg3)
{
  return *(int *)(arg1 + 0x1c) * arg3 + arg2;
}

#pragma code_seg(".text$007AA320")
void __fastcall FUN_007aa320(int arg1, int _edx, int arg2, int *arg3, int *arg4)
{
  *arg3 = arg2 % *(int *)(arg1 + 0x1c);
  *arg4 = arg2 / *(int *)(arg1 + 0x1c);
  return;
}

#pragma code_seg(".text$007AA4D0")
float10 __fastcall FUN_007aa4d0(int arg1)
{
  return (float10)*(float *)(arg1 + 0xc);
}
#pragma code_seg()
