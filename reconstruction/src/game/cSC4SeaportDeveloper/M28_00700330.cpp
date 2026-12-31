typedef unsigned char byte;
unsigned int __fastcall FUN_00700330(unsigned int arg1, int _edx, byte arg2);
unsigned int  FUN_00700e80();
unsigned char __fastcall FUN_00701090(int arg1);
unsigned int  FUN_007010a0();
unsigned int  GetSimulatorType_00701970();
unsigned int  FUN_00702030();
int FUN_006fe840(...);

#pragma code_seg(".text$00700330")
unsigned int __fastcall FUN_00700330(unsigned int arg1, int _edx, byte arg2)
{
  FUN_006fe840();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}

#pragma code_seg(".text$00700E80")
unsigned int  FUN_00700e80()
{
  return 0xea230a28;
}

#pragma code_seg(".text$00701090")
unsigned char __fastcall FUN_00701090(int arg1)
{
  return *(unsigned char *)(arg1 + 0x66);
}

#pragma code_seg(".text$007010A0")
unsigned int  FUN_007010a0()
{
  return 0x80;
}

#pragma code_seg(".text$00701970")
unsigned int  GetSimulatorType_00701970()
{
  return 0xea3957ad;
}

#pragma code_seg(".text$00702030")
unsigned int  FUN_00702030()
{
  return 0x2990c1e5;
}
#pragma code_seg()
