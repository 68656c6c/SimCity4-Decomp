typedef unsigned char byte;
typedef unsigned char undefined; typedef unsigned char undefined1;
typedef unsigned int undefined4;
undefined4 __fastcall FUN_0077e420(undefined4 arg1, int _edx, byte arg2);
undefined1  FUN_0078c760();
int FUN_005e5620(...);
int FUN_0077c4c0(...);
extern undefined DAT_00b4dfd0;

#pragma code_seg(".text$0077E420")
undefined4 __fastcall FUN_0077e420(undefined4 arg1, int _edx, byte arg2)
{
  FUN_0077c4c0();
  if ((arg2 & 1) != 0) {
    FUN_005e5620(arg1);
  }
  return arg1;
}

#pragma code_seg(".text$0078C760")
undefined1  FUN_0078c760()
{
  return DAT_00b4dfd0;
}
#pragma code_seg()
