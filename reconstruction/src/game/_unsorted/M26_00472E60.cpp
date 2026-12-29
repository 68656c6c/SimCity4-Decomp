int __fastcall FUN_00472e60(int arg1);
int __fastcall FUN_00472ed0(int *arg1, int _edx, int *arg2);
int __fastcall FUN_00472f20(int *arg1, int _edx, int *arg2);

#pragma code_seg(".text$00472E60")
int __fastcall FUN_00472e60(int arg1)
{
  return arg1 + -4;
}

#pragma code_seg(".text$00472ED0")
int __fastcall FUN_00472ed0(int *arg1, int _edx, int *arg2)
{
  return (*arg1 - arg1[1]) / 0x14 + (arg1[3] - arg2[3] >> 2) * 6 +
         (arg2[2] - *arg2) / 0x14 + -6;
}

#pragma code_seg(".text$00472F20")
int __fastcall FUN_00472f20(int *arg1, int _edx, int *arg2)
{
  return (arg1[3] - arg2[3] >> 2) * 0x10 + (*arg1 - arg1[1] >> 3) + -0x10 +
         (arg2[2] - *arg2 >> 3);
}
#pragma code_seg()
