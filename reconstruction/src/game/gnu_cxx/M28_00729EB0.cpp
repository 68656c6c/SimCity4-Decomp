typedef unsigned int uint; typedef unsigned char byte;
unsigned int  FUN_00729eb0();
bool  FUN_00729ec0(uint arg1, uint arg2);
unsigned int __fastcall FUN_0072a730(unsigned int arg1, int _edx, byte arg2);
int FUN_00489660(...);

#pragma code_seg(".text$00729EB0")
unsigned int  FUN_00729eb0()
{
  return 0x498f9b01;
}

#pragma code_seg(".text$00729EC0")
bool  FUN_00729ec0(uint arg1, uint arg2)
{
  return ((arg1 + 0xf0f0f0f >> 4 & 0x1010101) * 0xf & (arg1 ^ arg2)) == 0;
}

#pragma code_seg(".text$0072A730")
unsigned int __fastcall FUN_0072a730(unsigned int arg1, int _edx, byte arg2)
{
  FUN_00489660();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}
#pragma code_seg()
