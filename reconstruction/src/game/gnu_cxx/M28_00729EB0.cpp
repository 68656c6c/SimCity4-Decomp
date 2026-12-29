typedef unsigned int uint; typedef unsigned char byte;
typedef unsigned int undefined4;
undefined4  FUN_00729eb0();
bool  FUN_00729ec0(uint arg1, uint arg2);
undefined4 __fastcall FUN_0072a730(undefined4 arg1, int _edx, byte arg2);
int FUN_00489660(...);
int FUN_005e5620(...);

#pragma code_seg(".text$00729EB0")
undefined4  FUN_00729eb0()
{
  return 0x498f9b01;
}

#pragma code_seg(".text$00729EC0")
bool  FUN_00729ec0(uint arg1, uint arg2)
{
  return ((arg1 + 0xf0f0f0f >> 4 & 0x1010101) * 0xf & (arg1 ^ arg2)) == 0;
}

#pragma code_seg(".text$0072A730")
undefined4 __fastcall FUN_0072a730(undefined4 arg1, int _edx, byte arg2)
{
  FUN_00489660();
  if ((arg2 & 1) != 0) {
    FUN_005e5620(arg1);
  }
  return arg1;
}
#pragma code_seg()
