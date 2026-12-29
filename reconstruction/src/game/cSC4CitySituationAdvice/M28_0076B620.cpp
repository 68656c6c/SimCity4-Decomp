typedef unsigned char byte;
typedef unsigned char undefined1;
typedef unsigned int undefined4;
undefined4 __fastcall FUN_0076b620(int arg1);
undefined1 __fastcall FUN_0076b6a0(int arg1);
undefined4 __fastcall FUN_0076b840(undefined4 arg1, int _edx, byte arg2);
int FUN_005e5620(...);
int FUN_009baa36(...);

#pragma code_seg(".text$0076B620")
undefined4 __fastcall FUN_0076b620(int arg1)
{
  return *(undefined4 *)(arg1 + 0x148);
}

#pragma code_seg(".text$0076B6A0")
undefined1 __fastcall FUN_0076b6a0(int arg1)
{
  return *(undefined1 *)(arg1 + 0x28);
}

#pragma code_seg(".text$0076B840")
undefined4 __fastcall FUN_0076b840(undefined4 arg1, int _edx, byte arg2)
{
  FUN_009baa36();
  if ((arg2 & 1) != 0) {
    FUN_005e5620(arg1);
  }
  return arg1;
}
#pragma code_seg()
