typedef unsigned int undefined4;
void __fastcall FUN_0046b4e0(int arg1, int _edx, int arg2, undefined4 arg3);

#pragma code_seg(".text$0046B4E0")
void __fastcall FUN_0046b4e0(int arg1, int _edx, int arg2, undefined4 arg3)
{
  *(undefined4 *)(arg1 + 0x60 + arg2 * 4) = arg3;
  return;
}
#pragma code_seg()
