int __fastcall FUN_00556ed0(int arg1);
int __fastcall FUN_00556ee0(int arg1);

#pragma code_seg(".text$00556ED0")
int __fastcall FUN_00556ed0(int arg1)
{
  return *(int *)(arg1 + 0x2c8) - *(int *)(arg1 + 0x2c4) >> 2;
}

#pragma code_seg(".text$00556EE0")
int __fastcall FUN_00556ee0(int arg1)
{
  return *(int *)(arg1 + 700) - *(int *)(arg1 + 0x2b8) >> 2;
}
#pragma code_seg()
