typedef unsigned char undefined1;
void __fastcall FUN_0048c960(int arg1);
void __fastcall FUN_0048c970(int arg1);

#pragma code_seg(".text$0048C960")
void __fastcall FUN_0048c960(int arg1)
{
  *(undefined1 *)(arg1 + 0x28) = 1;
  return;
}

#pragma code_seg(".text$0048C970")
void __fastcall FUN_0048c970(int arg1)
{
  *(undefined1 *)(arg1 + 0x28) = 0;
  return;
}
#pragma code_seg()
