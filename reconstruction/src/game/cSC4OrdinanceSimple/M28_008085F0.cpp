int __fastcall FUN_008085f0(int arg1);
void __fastcall FUN_00808ec0(int *arg1);
unsigned int  FUN_00809120();
unsigned int __fastcall FUN_00809240(int arg1);
unsigned int __fastcall FUN_00809250(int arg1);

#pragma code_seg(".text$008085F0")
int __fastcall FUN_008085f0(int arg1)
{
  return arg1 + 0x1c;
}

#pragma code_seg(".text$00808EC0")
void __fastcall FUN_00808ec0(int *arg1)
{
  if (*arg1 != 0) {
    operator delete((void *)*arg1);
    *arg1 = 0;
    arg1[1] = 0;
    arg1[2] = 0;
    arg1[3] = -1;
    arg1[4] = 0;
  }
  return;
}

#pragma code_seg(".text$00809120")
unsigned int  FUN_00809120()
{
  return 0x9ac0e23c;
}

#pragma code_seg(".text$00809240")
unsigned int __fastcall FUN_00809240(int arg1)
{
  return *(unsigned int *)(arg1 + 0x70);
}

#pragma code_seg(".text$00809250")
unsigned int __fastcall FUN_00809250(int arg1)
{
  return *(unsigned int *)(arg1 + 100);
}
#pragma code_seg()
