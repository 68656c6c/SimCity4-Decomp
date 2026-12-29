typedef unsigned int uint;
typedef unsigned int undefined4;
typedef double float10;
void __fastcall FUN_007606b0(int *arg1);
undefined4 __fastcall FUN_007624c0(int arg1);
undefined4 __fastcall FUN_007624d0(int arg1);
float10 __fastcall FUN_007624e0(int arg1);
float10 __fastcall FUN_007624f0(int arg1);
float10 __fastcall FUN_00762500(int arg1);
void __fastcall FUN_00762510(int arg1, int _edx, uint arg2, char arg3);
bool __fastcall FUN_00762550(int arg1, int _edx, uint arg2);
undefined4 __fastcall FUN_00762700(int arg1);
void __fastcall FUN_00762a20(int arg1, int _edx, int arg2);
int FUN_00762770(...);
int FUN_0090cf63(...);

#pragma code_seg(".text$007606B0")
void __fastcall FUN_007606b0(int *arg1)
{
  int *pi1;
  int i2;
  int *pi3;
  
  pi1 = *(int **)(*arg1 + 4);
  i2 = *pi1;
  pi3 = (int *)pi1[1];
  *pi3 = i2;
  *(int **)(i2 + 4) = pi3;
  if (pi1[0xc] != 0) {
    FUN_0090cf63(pi1[0xc]);
  }
  if (pi1[2] != 0) {
    FUN_0090cf63(pi1[2]);
  }
  FUN_0090cf63(pi1);
  return;
}

#pragma code_seg(".text$007624C0")
undefined4 __fastcall FUN_007624c0(int arg1)
{
  return *(undefined4 *)(arg1 + 0x100);
}

#pragma code_seg(".text$007624D0")
undefined4 __fastcall FUN_007624d0(int arg1)
{
  return *(undefined4 *)(arg1 + 0xec);
}

#pragma code_seg(".text$007624E0")
float10 __fastcall FUN_007624e0(int arg1)
{
  return (float10)*(float *)(arg1 + 0xf0);
}

#pragma code_seg(".text$007624F0")
float10 __fastcall FUN_007624f0(int arg1)
{
  return (float10)*(float *)(arg1 + 0xf4);
}

#pragma code_seg(".text$00762500")
float10 __fastcall FUN_00762500(int arg1)
{
  return (float10)*(float *)(arg1 + 0xf8);
}

#pragma code_seg(".text$00762510")
void __fastcall FUN_00762510(int arg1, int _edx, uint arg2, char arg3)
{
  if (arg3 != '\0') {
    *(uint *)(arg1 + 0x104) = *(uint *)(arg1 + 0x104) | arg2;
    return;
  }
  *(uint *)(arg1 + 0x104) = *(uint *)(arg1 + 0x104) & ~arg2;
  return;
}

#pragma code_seg(".text$00762550")
bool __fastcall FUN_00762550(int arg1, int _edx, uint arg2)
{
  return (*(uint *)(arg1 + 0x104) & arg2) != 0;
}

#pragma code_seg(".text$00762700")
undefined4 __fastcall FUN_00762700(int arg1)
{
  return *(undefined4 *)(arg1 + 0xdc);
}

#pragma code_seg(".text$00762A20")
void __fastcall FUN_00762a20(int arg1, int _edx, int arg2)
{
  if (*(int *)(arg1 + 0xec) != arg2) {
    *(int *)(arg1 + 0xec) = arg2;
    FUN_00762770();
  }
  return;
}
#pragma code_seg()
