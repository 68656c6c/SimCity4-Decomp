typedef unsigned char undefined1;
typedef unsigned int undefined4;
void __fastcall FUN_0062c8c0(int arg1);
bool __fastcall FUN_0062c8f0(int arg1);
void __fastcall FUN_0062c950(int arg1, int _edx, undefined4 *arg2, undefined4 *arg3);
void __fastcall FUN_0062c9e0(int arg1, int _edx, undefined4 *arg2);

#pragma code_seg(".text$0062C8C0")
void __fastcall FUN_0062c8c0(int arg1)
{
  *(undefined1 *)(arg1 + 0x53) = 1;
  return;
}

#pragma code_seg(".text$0062C8F0")
bool __fastcall FUN_0062c8f0(int arg1)
{
  return *(int *)(arg1 + 0x20c) != 0;
}

#pragma code_seg(".text$0062C950")
void __fastcall FUN_0062c950(int arg1, int _edx, undefined4 *arg2, undefined4 *arg3)
{
  *arg2 = *(undefined4 *)(*(int *)(arg1 + 0x358) + 0x1c);
  *arg3 = *(undefined4 *)(*(int *)(arg1 + 0x358) + 0x20);
  return;
}

#pragma code_seg(".text$0062C9E0")
void __fastcall FUN_0062c9e0(int arg1, int _edx, undefined4 *arg2)
{
  int i1;
  
  i1 = *(int *)(*(int *)(arg1 + 0x54) + -8 + *(int *)(arg1 + 0x78) * 0xc);
  *arg2 = *(undefined4 *)(*(int *)(arg1 + 0x60) + i1 * 8);
  arg2[1] = *(undefined4 *)(*(int *)(arg1 + 0x60) + 4 + i1 * 8);
  return;
}
#pragma code_seg()
