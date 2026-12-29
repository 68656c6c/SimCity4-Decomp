typedef unsigned int undefined4;
undefined4  FUN_007045a0();
undefined4  FUN_00704770(int arg1, int arg2);

#pragma code_seg(".text$007045A0")
undefined4  FUN_007045a0()
{
  return 0x2990c142;
}

#pragma code_seg(".text$00704770")
undefined4  FUN_00704770(int arg1, int arg2)
{
  if (*(float *)(arg1 + 0x34) < *(float *)(arg2 + 0x34)) {
    return 1;
  }
  return 0;
}
#pragma code_seg()
