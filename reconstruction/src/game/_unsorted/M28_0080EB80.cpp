typedef unsigned int uint;
typedef unsigned int undefined4;
typedef int code(...);
undefined4  FUN_0080eb80();
undefined4  FUN_0080eda0();
undefined4  FUN_0080edf0();
undefined4  FUN_0080ee40();
int __fastcall FUN_00811b80(int arg1);
int __fastcall FUN_00811c90(int *arg1);

#pragma code_seg(".text$0080EB80")
undefined4  FUN_0080eb80()
{
  return 0x42bf1e18;
}

#pragma code_seg(".text$0080EDA0")
undefined4  FUN_0080eda0()
{
  return 0xc2bf1e04;
}

#pragma code_seg(".text$0080EDF0")
undefined4  FUN_0080edf0()
{
  return 0x2bf1dfa;
}

#pragma code_seg(".text$0080EE40")
undefined4  FUN_0080ee40()
{
  return 0xc2bf1dc5;
}

#pragma code_seg(".text$00811B80")
int __fastcall FUN_00811b80(int arg1)
{
  uint u1;
  uint u2;
  
  u1 = *(uint *)(arg1 + 0x10);
  u2 = *(uint *)(arg1 + 0x14);
  if (u1 == u2) {
    return 0;
  }
  if (u1 < u2) {
    return (int)(u2 - u1) >> 1;
  }
  return ((int)(u2 - *(int *)(arg1 + 4)) >> 1) + ((int)(*(int *)(arg1 + 8) - u1) >> 1);
}

#pragma code_seg(".text$00811C90")
int __fastcall FUN_00811c90(int *arg1)
{
  int i1;
  
  if (1 < (uint)arg1[1]) {
    i1 = arg1[1] - 1;
    arg1[1] = i1;
    return i1;
  }
  (**(code **)(*arg1 + 0x10))();
  return 0;
}
#pragma code_seg()
