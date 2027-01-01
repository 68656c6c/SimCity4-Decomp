typedef unsigned char byte;
unsigned int __fastcall FUN_007be6d0(unsigned int arg1, int _edx, byte arg2);
unsigned int  GZCOM_cSC4WinTextCLSID();
unsigned int __fastcall FUN_007be780(unsigned int arg1, int _edx, byte arg2);
int FUN_007be570(...);
int FUN_009c1a6b(...);

#pragma code_seg(".text$007BE6D0")
unsigned int __fastcall FUN_007be6d0(unsigned int arg1, int _edx, byte arg2)
{
  FUN_007be570();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}

#pragma code_seg(".text$007BE6F0")
unsigned int  GZCOM_cSC4WinTextCLSID()
{
  return 0xaa7cecfd;
}

#pragma code_seg(".text$007BE780")
unsigned int __fastcall FUN_007be780(unsigned int arg1, int _edx, byte arg2)
{
  FUN_009c1a6b();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}
#pragma code_seg()
