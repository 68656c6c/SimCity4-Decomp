typedef unsigned int uint; typedef unsigned char byte;
typedef unsigned char undefined; typedef unsigned char undefined1;
typedef unsigned int undefined4;
void  FUN_00620d80(byte arg1, undefined1 *arg2, undefined1 *arg3);
void __fastcall FUN_00620da0(int arg1, int _edx, int arg2, int arg3, int *arg4, int *arg5);
void __fastcall FUN_00620df0(byte *arg1, int _edx, int arg2, undefined4 *arg3, int *arg4, int *arg5);
int * __fastcall FUN_00622750(int *arg1);
int FUN_0090cf54(...);
extern undefined DAT_00b0b3d8;
extern undefined DAT_00b0b3f4;

#pragma code_seg(".text$00620D80")
void  FUN_00620d80(byte arg1, undefined1 *arg2, undefined1 *arg3)
{
  *arg2 = (&DAT_00b0b3d8)[arg1];
  *arg3 = (&DAT_00b0b3f4)[arg1];
  return;
}

#pragma code_seg(".text$00620DA0")
void __fastcall FUN_00620da0(int arg1, int _edx, int arg2, int arg3, int *arg4, int *arg5)
{
  char c1;
  
  c1 = (&DAT_00b0b3f4)[*(byte *)(arg1 + 4)];
  *arg4 = (char)(&DAT_00b0b3d8)[*(byte *)(arg1 + 4)] + arg2;
  *arg5 = c1 + arg3;
  return;
}

#pragma code_seg(".text$00620DF0")
void __fastcall FUN_00620df0(byte *arg1, int _edx, int arg2, undefined4 *arg3, int *arg4, int *arg5)
{
  byte b1;
  
  *arg4 = 0;
  *arg5 = 0;
  b1 = *arg1 & 7;
  if (b1 == 2) {
    *(undefined4 *)(arg2 + *arg4 * 4) = 0;
    *arg4 = *arg4 + 1;
  }
  else if ((b1 == 1) || (b1 == 3)) {
    *arg3 = 0;
    *arg5 = *arg5 + 1;
  }
  b1 = (byte)((uint)*(undefined4 *)arg1 >> 8) & 7;
  if (b1 == 2) {
    *(undefined4 *)(arg2 + *arg4 * 4) = 1;
    *arg4 = *arg4 + 1;
  }
  else if ((b1 == 1) || (b1 == 3)) {
    arg3[*arg5] = 1;
    *arg5 = *arg5 + 1;
  }
  b1 = arg1[2] & 7;
  if (b1 == 2) {
    *(undefined4 *)(arg2 + *arg4 * 4) = 2;
    *arg4 = *arg4 + 1;
  }
  else if ((b1 == 1) || (b1 == 3)) {
    arg3[*arg5] = 2;
    *arg5 = *arg5 + 1;
  }
  b1 = arg1[3] & 7;
  if (b1 == 2) {
    *(undefined4 *)(arg2 + *arg4 * 4) = 3;
    *arg4 = *arg4 + 1;
    return;
  }
  if ((b1 == 1) || (b1 == 3)) {
    arg3[*arg5] = 3;
    *arg5 = *arg5 + 1;
  }
  return;
}

#pragma code_seg(".text$00622750")
int * __fastcall FUN_00622750(int *arg1)
{
  undefined1 *pu1;
  
  *arg1 = 0;
  pu1 = (undefined1 *)FUN_0090cf54(0x34);
  *arg1 = (int)pu1;
  arg1[1] = 0;
  *pu1 = 0;
  *(undefined4 *)(*arg1 + 4) = 0;
  *(int *)(*arg1 + 8) = *arg1;
  *(int *)(*arg1 + 0xc) = *arg1;
  return arg1;
}
#pragma code_seg()
