typedef unsigned char byte;
typedef unsigned int undefined4;
undefined4 __fastcall FUN_007be6d0(undefined4 arg1, int _edx, byte arg2);
undefined4  FUN_007be6f0();
undefined4 __fastcall FUN_007be780(undefined4 arg1, int _edx, byte arg2);
int FUN_005e5620(...);
int FUN_007be570(...);
int FUN_009c1a6b(...);

#pragma code_seg(".text$007BE6D0")
undefined4 __fastcall FUN_007be6d0(undefined4 arg1, int _edx, byte arg2)
{
  FUN_007be570();
  if ((arg2 & 1) != 0) {
    FUN_005e5620(arg1);
  }
  return arg1;
}

#pragma code_seg(".text$007BE6F0")
undefined4  FUN_007be6f0()
{
  return 0xaa7cecfd;
}

#pragma code_seg(".text$007BE780")
undefined4 __fastcall FUN_007be780(undefined4 arg1, int _edx, byte arg2)
{
  FUN_009c1a6b();
  if ((arg2 & 1) != 0) {
    FUN_005e5620(arg1);
  }
  return arg1;
}
#pragma code_seg()
