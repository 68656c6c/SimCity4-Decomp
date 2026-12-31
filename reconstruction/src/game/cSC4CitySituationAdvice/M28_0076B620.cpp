typedef unsigned char byte;
unsigned int __fastcall FUN_0076b620(int arg1);
unsigned char __fastcall FUN_0076b6a0(int arg1);
unsigned int __fastcall FUN_0076b840(unsigned int arg1, int _edx, byte arg2);
int FUN_009baa36(...);

#pragma code_seg(".text$0076B620")
unsigned int __fastcall FUN_0076b620(int arg1)
{
  return *(unsigned int *)(arg1 + 0x148);
}

#pragma code_seg(".text$0076B6A0")
unsigned char __fastcall FUN_0076b6a0(int arg1)
{
  return *(unsigned char *)(arg1 + 0x28);
}

#pragma code_seg(".text$0076B840")
unsigned int __fastcall FUN_0076b840(unsigned int arg1, int _edx, byte arg2)
{
  FUN_009baa36();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}
#pragma code_seg()
