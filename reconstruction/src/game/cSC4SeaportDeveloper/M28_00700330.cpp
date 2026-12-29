typedef unsigned char byte;
typedef unsigned char undefined1;
typedef unsigned int undefined4;
undefined4 __fastcall FUN_00700330(undefined4 arg1, int _edx, byte arg2);
undefined4  FUN_00700e80();
undefined1 __fastcall FUN_00701090(int arg1);
undefined4  FUN_007010a0();
undefined4  GetSimulatorType_00701970();
undefined4  FUN_00702030();
int FUN_005e5620(...);
int FUN_006fe840(...);

#pragma code_seg(".text$00700330")
undefined4 __fastcall FUN_00700330(undefined4 arg1, int _edx, byte arg2)
{
  FUN_006fe840();
  if ((arg2 & 1) != 0) {
    FUN_005e5620(arg1);
  }
  return arg1;
}

#pragma code_seg(".text$00700E80")
undefined4  FUN_00700e80()
{
  return 0xea230a28;
}

#pragma code_seg(".text$00701090")
undefined1 __fastcall FUN_00701090(int arg1)
{
  return *(undefined1 *)(arg1 + 0x66);
}

#pragma code_seg(".text$007010A0")
undefined4  FUN_007010a0()
{
  return 0x80;
}

#pragma code_seg(".text$00701970")
undefined4  GetSimulatorType_00701970()
{
  return 0xea3957ad;
}

#pragma code_seg(".text$00702030")
undefined4  FUN_00702030()
{
  return 0x2990c1e5;
}
#pragma code_seg()
