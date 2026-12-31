typedef unsigned char byte;
unsigned int __fastcall FUN_007e3c40(unsigned int arg1, int _edx, byte arg2);
int FUN_00676770(...);

#pragma code_seg(".text$007E3C40")
unsigned int __fastcall FUN_007e3c40(unsigned int arg1, int _edx, byte arg2)
{
  FUN_00676770();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}
#pragma code_seg()
