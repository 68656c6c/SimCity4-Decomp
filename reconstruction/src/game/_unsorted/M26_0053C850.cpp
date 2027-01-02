typedef unsigned char byte;
void __fastcall SetCallNumber(int arg1, int _edx, unsigned short arg2);
int __fastcall FUN_0053ccb0(int arg1);
unsigned int __fastcall FUN_0053cf60(unsigned int arg1, int _edx, byte arg2);
int FUN_00504e70(...);
int FUN_0055ca60(...);

#pragma code_seg(".text$0053C850")
void __fastcall SetCallNumber(int arg1, int _edx, unsigned short arg2)
{
  *(unsigned short *)(arg1 + 0x270) = arg2;
  return;
}

#pragma code_seg(".text$0053CCB0")
int __fastcall FUN_0053ccb0(int arg1)
{
  return *(int *)(arg1 + 0x2d4) - *(int *)(arg1 + 0x2d0) >> 2;
}

#pragma code_seg(".text$0053CF60")
unsigned int __fastcall FUN_0053cf60(unsigned int arg1, int _edx, byte arg2)
{
  FUN_00504e70();
  if ((arg2 & 1) != 0) {
    FUN_0055ca60(arg1,0x2c4);
  }
  return arg1;
}
#pragma code_seg()
