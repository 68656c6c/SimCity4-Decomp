typedef unsigned char byte;
unsigned int  FUN_005f8fe0(char arg1);
int SC4GamePause(...);
unsigned char * __fastcall FUN_005f9320(unsigned char *arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5);
unsigned int __fastcall FUN_005f94f0(unsigned int arg1, int _edx, byte arg2);
unsigned short __fastcall FUN_005fd610(int arg1);
unsigned long long __fastcall FUN_005fd620(int arg1);
int FUN_009abf83(...);

#pragma code_seg(".text$005F8FE0")
unsigned int  FUN_005f8fe0(char arg1)
{
  if ((arg1 != '\\') && (arg1 != '/')) {
    return 0;
  }
  return 1;
}

#pragma code_seg(".text$005F9320")
unsigned char * __fastcall FUN_005f9320(unsigned char *arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5)
{
  *arg1 = (char)arg2;
  arg1[1] = (char)arg3;
  arg1[2] = (char)arg4;
  arg1[3] = (char)arg5;
  SC4GamePause(1,arg2,arg3,arg4,arg5);
  return arg1;
}

#pragma code_seg(".text$005F94F0")
unsigned int __fastcall FUN_005f94f0(unsigned int arg1, int _edx, byte arg2)
{
  FUN_009abf83();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}

#pragma code_seg(".text$005FD610")
unsigned short __fastcall FUN_005fd610(int arg1)
{
  return *(unsigned short *)(arg1 + 4);
}

#pragma code_seg(".text$005FD620")
unsigned long long __fastcall FUN_005fd620(int arg1)
{
  return *(unsigned long long *)(arg1 + 4);
}
#pragma code_seg()
