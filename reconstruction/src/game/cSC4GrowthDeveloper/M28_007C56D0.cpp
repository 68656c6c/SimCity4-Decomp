typedef unsigned int undefined4;
void  FUN_007c56d0(int arg1, int arg2);
void  FUN_007c5710(int arg1, int arg2);
undefined4  FUN_007c9f90();
undefined4 __fastcall FUN_007c9fb0(int arg1);
undefined4 __fastcall FUN_007c9fc0(int arg1);
undefined4 __fastcall FUN_007c9fd0(int arg1);
int FUN_007c3950(...);
int FUN_007c3a10(...);

#pragma code_seg(".text$007C56D0")
void  FUN_007c56d0(int arg1, int arg2)
{
  int i1;
  
  for (; 0 < arg2 + -1; arg2 = arg2 + (-1 - i1)) {
    i1 = FUN_007c3950(arg1,0,arg2 + -1);
    FUN_007c56d0(arg1,i1);
    arg1 = arg1 + 8 + i1 * 8;
  }
  return;
}

#pragma code_seg(".text$007C5710")
void  FUN_007c5710(int arg1, int arg2)
{
  int i1;
  
  for (; 0 < arg2 + -1; arg2 = arg2 + (-1 - i1)) {
    i1 = FUN_007c3a10(arg1,0,arg2 + -1);
    FUN_007c5710(arg1,i1);
    arg1 = arg1 + 8 + i1 * 8;
  }
  return;
}

#pragma code_seg(".text$007C9F90")
undefined4  FUN_007c9f90()
{
  return 0xe9c622d8;
}

#pragma code_seg(".text$007C9FB0")
undefined4 __fastcall FUN_007c9fb0(int arg1)
{
  return *(undefined4 *)(arg1 + 0x114);
}

#pragma code_seg(".text$007C9FC0")
undefined4 __fastcall FUN_007c9fc0(int arg1)
{
  return *(undefined4 *)(arg1 + 0x88);
}

#pragma code_seg(".text$007C9FD0")
undefined4 __fastcall FUN_007c9fd0(int arg1)
{
  return *(undefined4 *)(arg1 + 0x8c);
}
#pragma code_seg()
