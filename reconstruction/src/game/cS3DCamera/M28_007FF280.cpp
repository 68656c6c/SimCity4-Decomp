typedef unsigned int uint; typedef unsigned char byte;
typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined4;
void __fastcall FUN_007ff280(int arg1, int _edx, undefined4 *arg2);
void __fastcall FUN_007ff2c0(int arg1, int _edx, undefined4 *arg2);
void __fastcall FUN_007ff340(int arg1, int _edx, float *arg2, float *arg3, float *arg4, float *arg5, undefined4 *arg6, undefined4 *arg7);
undefined4  FUN_008005e0();
int __fastcall FUN_00800640(int arg1);
undefined4  FUN_00800bf0();
undefined1 * __fastcall FUN_00800d20(undefined1 *arg1);
undefined4 __fastcall FUN_00801700(int arg1);

#pragma code_seg(".text$007FF280")
void __fastcall FUN_007ff280(int arg1, int _edx, undefined4 *arg2)
{
  if (*(uint *)(arg1 + 0x16c) != (uint)*(byte *)(arg1 + 0x28)) {
    *(uint *)(arg1 + 0x16c) = (uint)*(byte *)(arg1 + 0x28);
  }
  *arg2 = *(undefined4 *)(arg1 + 0x160);
  arg2[1] = *(undefined4 *)(arg1 + 0x164);
  arg2[2] = *(undefined4 *)(arg1 + 0x168);
  return;
}

#pragma code_seg(".text$007FF2C0")
void __fastcall FUN_007ff2c0(int arg1, int _edx, undefined4 *arg2)
{
  *(int *)(arg1 + 0x17c) = *(int *)(arg1 + 0x17c) + 1;
  *(undefined4 *)(arg1 + 0x19c) = *arg2;
  *(undefined4 *)(arg1 + 0x1a0) = arg2[1];
  return;
}

#pragma code_seg(".text$007FF340")
void __fastcall FUN_007ff340(int arg1, int _edx, float *arg2, float *arg3, float *arg4, float *arg5, undefined4 *arg6, undefined4 *arg7)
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
  *arg6 = *(undefined4 *)(arg1 + 0x184);
  *arg7 = *(undefined4 *)(arg1 + 0x188);
  return;
}

#pragma code_seg(".text$008005E0")
undefined4  FUN_008005e0()
{
  return 0x3ab50e2a;
}

#pragma code_seg(".text$00800640")
int __fastcall FUN_00800640(int arg1)
{
  return arg1 + 0x30;
}

#pragma code_seg(".text$00800BF0")
undefined4  FUN_00800bf0()
{
  return 0x9ac0e23d;
}

#pragma code_seg(".text$00800D20")
undefined1 * __fastcall FUN_00800d20(undefined1 *arg1)
{
  undefined1 *pu1;
  int i2;
  
  *(undefined2 *)(arg1 + 2) = 0;
  i2 = 2;
  pu1 = arg1;
  do {
    *(undefined4 *)(pu1 + 0x10) = 0;
    pu1[0x14] = 3;
    pu1[0x15] = 3;
    pu1[0x16] = 1;
    pu1[0x17] = 1;
    pu1[0x18] = 1;
    pu1[0x19] = 0;
    pu1[0x1a] = 0;
    *(undefined4 *)(pu1 + 0x1c) = 0x3f800000;
    i2 = i2 + -1;
    pu1 = pu1 + 0x14;
  } while (i2 != 0);
  return arg1;
}

#pragma code_seg(".text$00801700")
undefined4 __fastcall FUN_00801700(int arg1)
{
  return *(undefined4 *)(arg1 + -0x10);
}
#pragma code_seg()
