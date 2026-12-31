typedef unsigned int uint; typedef unsigned char byte;
void  FUN_00620d80(byte arg1, unsigned char *arg2, unsigned char *arg3);
void __fastcall FUN_00620da0(int arg1, int _edx, int arg2, int arg3, int *arg4, int *arg5);
void __fastcall FUN_00620df0(byte *arg1, int _edx, int arg2, unsigned int *arg3, int *arg4, int *arg5);
int * __fastcall FUN_00622750(int *arg1);
void *RZSTLAlloc(unsigned size);
extern unsigned char DAT_00b0b3d8;
extern unsigned char DAT_00b0b3f4;

#pragma code_seg(".text$00620D80")
void  FUN_00620d80(byte arg1, unsigned char *arg2, unsigned char *arg3)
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
void __fastcall FUN_00620df0(byte *arg1, int _edx, int arg2, unsigned int *arg3, int *arg4, int *arg5)
{
  byte b1;
  
  *arg4 = 0;
  *arg5 = 0;
  b1 = *arg1 & 7;
  if (b1 == 2) {
    *(unsigned int *)(arg2 + *arg4 * 4) = 0;
    *arg4 = *arg4 + 1;
  }
  else if ((b1 == 1) || (b1 == 3)) {
    *arg3 = 0;
    *arg5 = *arg5 + 1;
  }
  b1 = (byte)((uint)*(unsigned int *)arg1 >> 8) & 7;
  if (b1 == 2) {
    *(unsigned int *)(arg2 + *arg4 * 4) = 1;
    *arg4 = *arg4 + 1;
  }
  else if ((b1 == 1) || (b1 == 3)) {
    arg3[*arg5] = 1;
    *arg5 = *arg5 + 1;
  }
  b1 = arg1[2] & 7;
  if (b1 == 2) {
    *(unsigned int *)(arg2 + *arg4 * 4) = 2;
    *arg4 = *arg4 + 1;
  }
  else if ((b1 == 1) || (b1 == 3)) {
    arg3[*arg5] = 2;
    *arg5 = *arg5 + 1;
  }
  b1 = arg1[3] & 7;
  if (b1 == 2) {
    *(unsigned int *)(arg2 + *arg4 * 4) = 3;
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
  unsigned char *pu1;
  
  *arg1 = 0;
  pu1 = (unsigned char *)RZSTLAlloc(0x34);
  *arg1 = (int)pu1;
  arg1[1] = 0;
  *pu1 = 0;
  *(unsigned int *)(*arg1 + 4) = 0;
  *(int *)(*arg1 + 8) = *arg1;
  *(int *)(*arg1 + 0xc) = *arg1;
  return arg1;
}
#pragma code_seg()
