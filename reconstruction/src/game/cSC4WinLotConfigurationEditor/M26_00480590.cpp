typedef unsigned char undefined1;
void __fastcall FUN_00480590(int arg1, int _edx, undefined1 arg2);
int FUN_0047f0b0(...);

#pragma code_seg(".text$00480590")
void __fastcall FUN_00480590(int arg1, int _edx, undefined1 arg2)
{
  *(undefined1 *)(arg1 + 300) = arg2;
  FUN_0047f0b0();
  return;
}
#pragma code_seg()
