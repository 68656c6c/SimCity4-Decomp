//@@block 00458BD0
void __fastcall FUN_00458bd0(int arg1, int _edx, float *arg2);



















#pragma code_seg(".text$00458BD0")
void __fastcall FUN_00458bd0(int arg1, int _edx, float *arg2)
{
  float f1;
  float f2;
  float f3;

  f2 = (*(float *)(arg1 + 0x44) - *(float *)(arg1 + 0x38)) * 0.5f;
  f1 = *(float *)(arg1 + 0x48) - *(float *)(arg1 + 0x3c);
  f3 = (*(float *)(arg1 + 0x4c) - *(float *)(arg1 + 0x40)) * 0.5f;
  *(float *)(arg1 + 0x38) = *arg2 - f2;
  *(float *)(arg1 + 0x44) = f2 + *arg2;
  *(float *)(arg1 + 0x3c) = arg2[1];
  *(float *)(arg1 + 0x48) = f1 + arg2[1];
  *(float *)(arg1 + 0x40) = arg2[2] - f3;
  *(float *)(arg1 + 0x4c) = f3 + arg2[2];
  return;
}

























































