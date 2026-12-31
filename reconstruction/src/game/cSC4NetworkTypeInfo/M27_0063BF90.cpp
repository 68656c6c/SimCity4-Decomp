void __fastcall FUN_0063bf90(int arg1);
void __fastcall FUN_0063f780(int arg1, int _edx, unsigned int arg2);
int FUN_0063f700(...);

#pragma code_seg(".text$0063BF90")
void __fastcall FUN_0063bf90(int arg1)
{
  *(unsigned char *)(arg1 + 4) = 1;
  return;
}

#pragma code_seg(".text$0063F780")
void __fastcall FUN_0063f780(int arg1, int _edx, unsigned int arg2)
{
  FUN_0063f700(arg2,arg1 + 0x3c);
  return;
}
#pragma code_seg()
