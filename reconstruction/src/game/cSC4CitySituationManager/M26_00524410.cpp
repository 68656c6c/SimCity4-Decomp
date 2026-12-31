typedef unsigned char byte;
unsigned int __fastcall FUN_00524410(unsigned int arg1, int _edx, byte arg2);
unsigned int __fastcall FUN_00524580(int arg1);
unsigned char  GetMaxCSI_005245C0();
int FUN_00504e70(...);
int FUN_0055ca60(...);
extern unsigned char DAT_00b21d34;

#pragma code_seg(".text$00524410")
unsigned int __fastcall FUN_00524410(unsigned int arg1, int _edx, byte arg2)
{
  FUN_00504e70();
  if ((arg2 & 1) != 0) {
    FUN_0055ca60(arg1,0x2b8);
  }
  return arg1;
}

#pragma code_seg(".text$00524580")
unsigned int __fastcall FUN_00524580(int arg1)
{
  if ((*(int *)(arg1 + 0xa48) != 1) && (*(int *)(arg1 + 0xa48) != 2)) {
    return 0;
  }
  return 1;
}

#pragma code_seg(".text$005245C0")
unsigned char  GetMaxCSI_005245C0()
{
  return DAT_00b21d34;
}
#pragma code_seg()
