typedef unsigned char byte;
int FUN_00663030(...);
int FUN_00663ac0(...);
void  FUN_00663d20(int arg1, int arg2, unsigned int arg3);
unsigned int __fastcall FUN_00665c10(unsigned int arg1, int _edx, byte arg2);
int FUN_00665c30(...);

#pragma code_seg(".text$00663D20")
void  FUN_00663d20(int arg1, int arg2, unsigned int arg3)
{
  if (0x10 < (arg2 - arg1) / 0x14) {
    FUN_00663ac0(arg1,arg1 + 0x140,arg3);
    FUN_00663030(arg1 + 0x140,arg2,0,arg3);
    return;
  }
  FUN_00663ac0(arg1,arg2,arg3);
  return;
}

#pragma code_seg(".text$00665C10")
unsigned int __fastcall FUN_00665c10(unsigned int arg1, int _edx, byte arg2)
{
  FUN_00665c30();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}
#pragma code_seg()
