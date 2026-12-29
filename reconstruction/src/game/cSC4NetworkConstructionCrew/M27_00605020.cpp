typedef unsigned char byte;
typedef unsigned char undefined; typedef unsigned char undefined1;
typedef unsigned int undefined4;
undefined4 __fastcall FUN_00605020(undefined4 arg1, int _edx, byte arg2);
undefined1  StaticShutdown_00605640();
undefined4  FUN_0060a7c0();
undefined4  FUN_0060c720();
int FUN_00604ca0(...);
int FUN_0061e300(...);
extern undefined DAT_00b43e60;

#pragma code_seg(".text$00605020")
undefined4 __fastcall FUN_00605020(undefined4 arg1, int _edx, byte arg2)
{
  FUN_00604ca0();
  if ((arg2 & 1) != 0) {
    FUN_0061e300(arg1);
  }
  return arg1;
}

#pragma code_seg(".text$00605640")
undefined1  StaticShutdown_00605640()
{
  if (DAT_00b43e60 != '\0') {
    DAT_00b43e60 = '\0';
  }
  return 1;
}

#pragma code_seg(".text$0060A7C0")
undefined4  FUN_0060a7c0()
{
  return 0x4b8ea424;
}

#pragma code_seg(".text$0060C720")
undefined4  FUN_0060c720()
{
  return 0xe9a6cd3b;
}
#pragma code_seg()
