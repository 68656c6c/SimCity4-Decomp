typedef unsigned char undefined1;
typedef unsigned int undefined4;
void __fastcall FUN_007b2410(int arg1, int _edx, undefined1 arg2, undefined1 arg3);
void __fastcall FUN_007b30b0(int arg1, int _edx, undefined1 arg2, undefined1 arg3);
void __fastcall FUN_007b30d0(int arg1, int _edx, undefined1 arg2);
void __fastcall FUN_007b30f0(int arg1, int _edx, undefined4 arg2);
int FUN_007b29e0(...);

#pragma code_seg(".text$007B2410")
void __fastcall FUN_007b2410(int arg1, int _edx, undefined1 arg2, undefined1 arg3)
{
  *(undefined1 *)(arg1 + 0x111) = arg2;
  *(undefined1 *)(arg1 + 0x112) = arg3;
  return;
}

#pragma code_seg(".text$007B30B0")
void __fastcall FUN_007b30b0(int arg1, int _edx, undefined1 arg2, undefined1 arg3)
{
  *(undefined1 *)(arg1 + 0x114) = arg2;
  *(undefined1 *)(arg1 + 0x115) = arg3;
  FUN_007b29e0();
  return;
}

#pragma code_seg(".text$007B30D0")
void __fastcall FUN_007b30d0(int arg1, int _edx, undefined1 arg2)
{
  *(undefined1 *)(arg1 + 0x113) = arg2;
  FUN_007b29e0();
  return;
}

#pragma code_seg(".text$007B30F0")
void __fastcall FUN_007b30f0(int arg1, int _edx, undefined4 arg2)
{
  *(undefined4 *)(arg1 + 0x118) = arg2;
  FUN_007b29e0();
  return;
}
#pragma code_seg()
