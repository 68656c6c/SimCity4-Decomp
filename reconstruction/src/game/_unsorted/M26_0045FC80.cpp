typedef unsigned short undefined2;
typedef unsigned int undefined4;
undefined2 __fastcall FUN_0045fc80(int arg1, int _edx, int arg2, int arg3);
void __fastcall FUN_0045fca0(int arg1, int _edx, int arg2, int arg3, undefined2 arg4);
undefined4 __fastcall FUN_0045ff50(int arg1, int _edx, int arg2, int arg3);
void __fastcall FUN_0045ff70(int arg1, int _edx, int arg2, int arg3, undefined4 arg4);

#pragma code_seg(".text$0045FC80")
undefined2 __fastcall FUN_0045fc80(int arg1, int _edx, int arg2, int arg3)
{
  return *(undefined2 *)(*(int *)(*(int *)(arg1 + 0x38) + arg2 * 0xc) + arg3 * 2);
}

#pragma code_seg(".text$0045FCA0")
void __fastcall FUN_0045fca0(int arg1, int _edx, int arg2, int arg3, undefined2 arg4)
{
  *(undefined2 *)(*(int *)(*(int *)(arg1 + 0x38) + arg2 * 0xc) + arg3 * 2) = arg4;
  return;
}

#pragma code_seg(".text$0045FF50")
undefined4 __fastcall FUN_0045ff50(int arg1, int _edx, int arg2, int arg3)
{
  return *(undefined4 *)(*(int *)(*(int *)(arg1 + 0x38) + arg2 * 0xc) + arg3 * 4);
}

#pragma code_seg(".text$0045FF70")
void __fastcall FUN_0045ff70(int arg1, int _edx, int arg2, int arg3, undefined4 arg4)
{
  *(undefined4 *)(*(int *)(*(int *)(arg1 + 0x38) + arg2 * 0xc) + arg3 * 4) = arg4;
  return;
}
#pragma code_seg()
