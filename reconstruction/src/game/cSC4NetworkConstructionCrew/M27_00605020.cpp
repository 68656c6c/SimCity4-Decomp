typedef unsigned char byte;
unsigned int __fastcall FUN_00605020(unsigned int arg1, int _edx, byte arg2);
unsigned char  StaticShutdown_00605640();
unsigned int  GZCOM_cSC4NetworkLayoutCustomViewCLSID();
unsigned int  FUN_0060c720();
int FUN_00604ca0(...);
int FUN_0061e300(...);
extern unsigned char DAT_00b43e60;

#pragma code_seg(".text$00605020")
unsigned int __fastcall FUN_00605020(unsigned int arg1, int _edx, byte arg2)
{
  FUN_00604ca0();
  if ((arg2 & 1) != 0) {
    FUN_0061e300(arg1);
  }
  return arg1;
}

#pragma code_seg(".text$00605640")
unsigned char  StaticShutdown_00605640()
{
  if (DAT_00b43e60 != '\0') {
    DAT_00b43e60 = '\0';
  }
  return 1;
}

#pragma code_seg(".text$0060A7C0")
unsigned int  GZCOM_cSC4NetworkLayoutCustomViewCLSID()
{
  return 0x4b8ea424;
}

#pragma code_seg(".text$0060C720")
unsigned int  FUN_0060c720()
{
  return 0xe9a6cd3b;
}
#pragma code_seg()
