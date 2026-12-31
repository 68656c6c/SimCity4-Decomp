void __fastcall FUN_007b2410(int arg1, int _edx, unsigned char arg2, unsigned char arg3);
void __fastcall FUN_007b30b0(int arg1, int _edx, unsigned char arg2, unsigned char arg3);
void __fastcall FUN_007b30d0(int arg1, int _edx, unsigned char arg2);
void __fastcall FUN_007b30f0(int arg1, int _edx, unsigned int arg2);
int FUN_007b29e0(...);

#pragma code_seg(".text$007B2410")
void __fastcall FUN_007b2410(int arg1, int _edx, unsigned char arg2, unsigned char arg3)
{
  *(unsigned char *)(arg1 + 0x111) = arg2;
  *(unsigned char *)(arg1 + 0x112) = arg3;
  return;
}

#pragma code_seg(".text$007B30B0")
void __fastcall FUN_007b30b0(int arg1, int _edx, unsigned char arg2, unsigned char arg3)
{
  *(unsigned char *)(arg1 + 0x114) = arg2;
  *(unsigned char *)(arg1 + 0x115) = arg3;
  FUN_007b29e0();
  return;
}

#pragma code_seg(".text$007B30D0")
void __fastcall FUN_007b30d0(int arg1, int _edx, unsigned char arg2)
{
  *(unsigned char *)(arg1 + 0x113) = arg2;
  FUN_007b29e0();
  return;
}

#pragma code_seg(".text$007B30F0")
void __fastcall FUN_007b30f0(int arg1, int _edx, unsigned int arg2)
{
  *(unsigned int *)(arg1 + 0x118) = arg2;
  FUN_007b29e0();
  return;
}
#pragma code_seg()
