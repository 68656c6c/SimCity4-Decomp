typedef unsigned char byte;
int __fastcall FUN_00546960(int arg1, int _edx, byte arg2);
void __fastcall FUN_00546cb0(int arg1, int _edx, unsigned int *arg2);
int FUN_00504e30(...);

#pragma code_seg(".text$00546960")
int __fastcall FUN_00546960(int arg1, int _edx, byte arg2)
{
  FUN_00504e30();
  if (((arg2 & 1) != 0) && (arg1 != 0)) {
    operator delete((void *)arg1);
  }
  return arg1;
}

#pragma code_seg(".text$00546CB0")
void __fastcall FUN_00546cb0(int arg1, int _edx, unsigned int *arg2)
{
  *(unsigned int *)(arg1 + 0x274) = *arg2;
  return;
}
#pragma code_seg()
