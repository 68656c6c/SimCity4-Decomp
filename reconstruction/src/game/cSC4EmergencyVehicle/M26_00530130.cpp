int __fastcall FUN_00530130(int *arg1);

#pragma code_seg(".text$00530130")
int __fastcall FUN_00530130(int *arg1)
{
  return (arg1[4] - arg1[5]) / 0xc + (arg1[7] - arg1[3] >> 2) * 10 +
         (arg1[2] - *arg1) / 0xc + -10;
}
#pragma code_seg()
