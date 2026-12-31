unsigned short __fastcall FUN_0045fc80(int arg1, int _edx, int arg2, int arg3);
void __fastcall FUN_0045fca0(int arg1, int _edx, int arg2, int arg3, unsigned short arg4);
unsigned int __fastcall FUN_0045ff50(int arg1, int _edx, int arg2, int arg3);
void __fastcall FUN_0045ff70(int arg1, int _edx, int arg2, int arg3, unsigned int arg4);

#pragma code_seg(".text$0045FC80")
unsigned short __fastcall FUN_0045fc80(int arg1, int _edx, int arg2, int arg3)
{
  return *(unsigned short *)(*(int *)(*(int *)(arg1 + 0x38) + arg2 * 0xc) + arg3 * 2);
}

#pragma code_seg(".text$0045FCA0")
void __fastcall FUN_0045fca0(int arg1, int _edx, int arg2, int arg3, unsigned short arg4)
{
  *(unsigned short *)(*(int *)(*(int *)(arg1 + 0x38) + arg2 * 0xc) + arg3 * 2) = arg4;
  return;
}

#pragma code_seg(".text$0045FF50")
unsigned int __fastcall FUN_0045ff50(int arg1, int _edx, int arg2, int arg3)
{
  return *(unsigned int *)(*(int *)(*(int *)(arg1 + 0x38) + arg2 * 0xc) + arg3 * 4);
}

#pragma code_seg(".text$0045FF70")
void __fastcall FUN_0045ff70(int arg1, int _edx, int arg2, int arg3, unsigned int arg4)
{
  *(unsigned int *)(*(int *)(*(int *)(arg1 + 0x38) + arg2 * 0xc) + arg3 * 4) = arg4;
  return;
}
#pragma code_seg()
