typedef unsigned char byte;
typedef unsigned int undefined4;
undefined4 __fastcall FUN_007e3c40(undefined4 arg1, int _edx, byte arg2);
int FUN_005e5620(...);
int FUN_00676770(...);

#pragma code_seg(".text$007E3C40")
undefined4 __fastcall FUN_007e3c40(undefined4 arg1, int _edx, byte arg2)
{
  FUN_00676770();
  if ((arg2 & 1) != 0) {
    FUN_005e5620(arg1);
  }
  return arg1;
}
#pragma code_seg()
