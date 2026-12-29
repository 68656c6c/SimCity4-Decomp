typedef unsigned char byte;
typedef unsigned int undefined4;
undefined4  FUN_00829910();
undefined4 __fastcall FUN_00829ff0(undefined4 arg1, int _edx, byte arg2);
void __fastcall FUN_0082a2d0(int arg1, int _edx, undefined4 arg2, undefined4 arg3);
undefined4  FUN_0082abd0();
int FUN_005e5620(...);
int FUN_00829db0(...);
int FUN_0082a010(...);

#pragma code_seg(".text$00829910")
undefined4  FUN_00829910()
{
  return 0x8b3255f9;
}

#pragma code_seg(".text$00829FF0")
undefined4 __fastcall FUN_00829ff0(undefined4 arg1, int _edx, byte arg2)
{
  FUN_00829db0();
  if ((arg2 & 1) != 0) {
    FUN_005e5620(arg1);
  }
  return arg1;
}

#pragma code_seg(".text$0082A2D0")
void __fastcall FUN_0082a2d0(int arg1, int _edx, undefined4 arg2, undefined4 arg3)
{
  *(undefined4 *)(arg1 + 8) = arg2;
  *(undefined4 *)(arg1 + 0xc) = arg3;
  FUN_0082a010();
  return;
}

#pragma code_seg(".text$0082ABD0")
undefined4  FUN_0082abd0()
{
  return 0xab300b20;
}
#pragma code_seg()
