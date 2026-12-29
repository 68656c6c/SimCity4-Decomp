typedef unsigned char undefined1;
typedef unsigned int undefined4;
undefined1 __fastcall FUN_004de530(int arg1);
int * __fastcall FUN_004de7b0(int *arg1);
int FUN_004de330(...);
int FUN_0090cf54(...);

#pragma code_seg(".text$004DE530")
undefined1 __fastcall FUN_004de530(int arg1)
{
  FUN_004de330();
  *(undefined1 *)(arg1 + 0x28) = 0;
  return 1;
}

#pragma code_seg(".text$004DE7B0")
int * __fastcall FUN_004de7b0(int *arg1)
{
  undefined1 *pu1;
  
  *arg1 = 0;
  pu1 = (undefined1 *)FUN_0090cf54(0x24);
  *arg1 = (int)pu1;
  arg1[1] = 0;
  *pu1 = 0;
  *(undefined4 *)(*arg1 + 4) = 0;
  *(int *)(*arg1 + 8) = *arg1;
  *(int *)(*arg1 + 0xc) = *arg1;
  return arg1;
}
#pragma code_seg()
