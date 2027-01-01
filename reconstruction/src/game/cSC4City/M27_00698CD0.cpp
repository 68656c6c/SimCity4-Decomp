int __fastcall FUN_00698cd0(int arg1);
unsigned int __fastcall FUN_00698ce0(int arg1);
unsigned int __fastcall FUN_00698cf0(int arg1);
unsigned char __fastcall CheatIgnorePower(int arg1);
unsigned char __fastcall CheatIgnoreCaps(int arg1);
unsigned char __fastcall CheatCoffeeBar(int arg1);

#pragma code_seg(".text$00698CD0")
int __fastcall FUN_00698cd0(int arg1)
{
  return arg1 + 0x5c;
}

#pragma code_seg(".text$00698CE0")
unsigned int __fastcall FUN_00698ce0(int arg1)
{
  return *(unsigned int *)(arg1 + 0x6c);
}

#pragma code_seg(".text$00698CF0")
unsigned int __fastcall FUN_00698cf0(int arg1)
{
  return *(unsigned int *)(arg1 + 0x48);
}

#pragma code_seg(".text$00698D00")
unsigned char __fastcall CheatIgnorePower(int arg1)
{
  return *(unsigned char *)(arg1 + 0xde);
}

#pragma code_seg(".text$00698D10")
unsigned char __fastcall CheatIgnoreCaps(int arg1)
{
  return *(unsigned char *)(arg1 + 0xdf);
}

#pragma code_seg(".text$00698D20")
unsigned char __fastcall CheatCoffeeBar(int arg1)
{
  return *(unsigned char *)(arg1 + 0xe1);
}
#pragma code_seg()
