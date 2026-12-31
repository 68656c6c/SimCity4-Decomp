typedef unsigned char byte;
unsigned int __fastcall FUN_007cb090(unsigned int arg1, int _edx, byte arg2);
void __fastcall FUN_007cb990(int arg1, int _edx, unsigned int *arg2, unsigned int *arg3);
void __fastcall FUN_007cb9f0(int arg1, int _edx, unsigned int *arg2, unsigned int *arg3);
void __fastcall FUN_007cba10(int arg1, int _edx, unsigned int *arg2, unsigned int arg3);
unsigned int  FUN_007ccbf0();
unsigned int  FUN_007ce130();
void __fastcall FUN_007cef00(int *arg1);
int FUN_007ca020(...);
void RZSTLFree(void *block);

#pragma code_seg(".text$007CB090")
unsigned int __fastcall FUN_007cb090(unsigned int arg1, int _edx, byte arg2)
{
  FUN_007ca020();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}

#pragma code_seg(".text$007CB990")
void __fastcall FUN_007cb990(int arg1, int _edx, unsigned int *arg2, unsigned int *arg3)
{
  *arg2 = *(unsigned int *)(arg1 + 300);
  *arg3 = *(unsigned int *)(arg1 + 0x130);
  return;
}

#pragma code_seg(".text$007CB9F0")
void __fastcall FUN_007cb9f0(int arg1, int _edx, unsigned int *arg2, unsigned int *arg3)
{
  *arg2 = *(unsigned int *)(arg1 + 0x124);
  *arg3 = *(unsigned int *)(arg1 + 0x128);
  return;
}

#pragma code_seg(".text$007CBA10")
void __fastcall FUN_007cba10(int arg1, int _edx, unsigned int *arg2, unsigned int arg3)
{
  arg2[1] = 0;
  switch(arg3) {
  case 0:
    *arg2 = 0;
    arg2[2] = 0;
    return;
  case 1:
    *arg2 = *(unsigned int *)(arg1 + 0x158);
    arg2[2] = 0;
    return;
  case 2:
    *arg2 = *(unsigned int *)(arg1 + 0x158);
    arg2[2] = *(unsigned int *)(arg1 + 0x15c);
    return;
  case 3:
    *arg2 = 0;
    arg2[2] = *(unsigned int *)(arg1 + 0x15c);
  }
  return;
}

#pragma code_seg(".text$007CCBF0")
unsigned int  FUN_007ccbf0()
{
  return 0xc9c628ec;
}

#pragma code_seg(".text$007CE130")
unsigned int  FUN_007ce130()
{
  return 0xa1d8285;
}

#pragma code_seg(".text$007CEF00")
void __fastcall FUN_007cef00(int *arg1)
{
  if (arg1[6] != 0) {
    RZSTLFree((void *)arg1[6]);
  }
  if (arg1[3] != 0) {
    RZSTLFree((void *)arg1[3]);
  }
  if (*arg1 != 0) {
    RZSTLFree((void *)*arg1);
  }
  return;
}
#pragma code_seg()
