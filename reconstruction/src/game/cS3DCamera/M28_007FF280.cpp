typedef unsigned int uint; typedef unsigned char byte;
void __fastcall FUN_007ff280(int arg1, int _edx, unsigned int *arg2);
void __fastcall FUN_007ff2c0(int arg1, int _edx, unsigned int *arg2);
void __fastcall GetViewVolume(int arg1, int _edx, float *arg2, float *arg3, float *arg4, float *arg5, unsigned int *arg6, unsigned int *arg7);
unsigned int  FUN_008005e0();
int __fastcall FUN_00800640(int arg1);
unsigned int  FUN_00800bf0();
unsigned char * __fastcall FUN_00800d20(unsigned char *arg1);
unsigned int __fastcall FUN_00801700(int arg1);

#pragma code_seg(".text$007FF280")
void __fastcall FUN_007ff280(int arg1, int _edx, unsigned int *arg2)
{
  if (*(uint *)(arg1 + 0x16c) != (uint)*(byte *)(arg1 + 0x28)) {
    *(uint *)(arg1 + 0x16c) = (uint)*(byte *)(arg1 + 0x28);
  }
  *arg2 = *(unsigned int *)(arg1 + 0x160);
  arg2[1] = *(unsigned int *)(arg1 + 0x164);
  arg2[2] = *(unsigned int *)(arg1 + 0x168);
  return;
}

#pragma code_seg(".text$007FF2C0")
void __fastcall FUN_007ff2c0(int arg1, int _edx, unsigned int *arg2)
{
  *(int *)(arg1 + 0x17c) = *(int *)(arg1 + 0x17c) + 1;
  *(unsigned int *)(arg1 + 0x19c) = *arg2;
  *(unsigned int *)(arg1 + 0x1a0) = arg2[1];
  return;
}

#pragma code_seg(".text$007FF340")
void __fastcall GetViewVolume(int arg1, int _edx, float *arg2, float *arg3, float *arg4, float *arg5, unsigned int *arg6, unsigned int *arg7)
{
  float f1;
  float f2;
  
  f1 = ((*(float *)(arg1 + 400) - *(float *)(arg1 + 0x18c)) / *(float *)(arg1 + 8)) *
          *(float *)(arg1 + 0x19c);
  f2 = ((*(float *)(arg1 + 0x198) - *(float *)(arg1 + 0x194)) / *(float *)(arg1 + 0xc))
          * *(float *)(arg1 + 0x1a0);
  *arg2 = f1 + *(float *)(arg1 + 0x18c);
  *arg3 = f1 + *(float *)(arg1 + 400);
  *arg4 = *(float *)(arg1 + 0x198) - f2;
  *arg5 = *(float *)(arg1 + 0x194) - f2;
  *arg6 = *(unsigned int *)(arg1 + 0x184);
  *arg7 = *(unsigned int *)(arg1 + 0x188);
  return;
}

#pragma code_seg(".text$008005E0")
unsigned int  FUN_008005e0()
{
  return 0x3ab50e2a;
}

#pragma code_seg(".text$00800640")
int __fastcall FUN_00800640(int arg1)
{
  return arg1 + 0x30;
}

#pragma code_seg(".text$00800BF0")
unsigned int  FUN_00800bf0()
{
  return 0x9ac0e23d;
}

#pragma code_seg(".text$00800D20")
unsigned char * __fastcall FUN_00800d20(unsigned char *arg1)
{
  unsigned char *pu1;
  int i2;
  
  *(unsigned short *)(arg1 + 2) = 0;
  i2 = 2;
  pu1 = arg1;
  do {
    *(unsigned int *)(pu1 + 0x10) = 0;
    pu1[0x14] = 3;
    pu1[0x15] = 3;
    pu1[0x16] = 1;
    pu1[0x17] = 1;
    pu1[0x18] = 1;
    pu1[0x19] = 0;
    pu1[0x1a] = 0;
    *(unsigned int *)(pu1 + 0x1c) = 0x3f800000;
    i2 = i2 + -1;
    pu1 = pu1 + 0x14;
  } while (i2 != 0);
  return arg1;
}

#pragma code_seg(".text$00801700")
unsigned int __fastcall FUN_00801700(int arg1)
{
  return *(unsigned int *)(arg1 + -0x10);
}
#pragma code_seg()
