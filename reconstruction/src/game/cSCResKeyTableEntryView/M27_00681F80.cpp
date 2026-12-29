typedef unsigned char byte;
typedef unsigned int undefined4;
typedef int code(...);
undefined4 __fastcall FUN_00681f80(int arg1, int _edx, int *arg2);
undefined4  GetGZCLSID_00683260();
void __fastcall FUN_006832a0(int arg1, int _edx, int arg2, undefined4 *arg3);
void __fastcall FUN_006833a0(int arg1, int _edx, code *arg2, undefined4 arg3);
int __fastcall FUN_006833d0(int arg1);
void __fastcall FUN_006834c0(int arg1);
int FUN_00683e20(...);
void __fastcall FUN_00683f20(int arg1, int _edx, undefined4 *arg2);
undefined4 __fastcall FUN_00684240(undefined4 arg1, int _edx, byte arg2);
int FUN_005e5620(...);

#pragma code_seg(".text$00681F80")
undefined4 __fastcall FUN_00681f80(int arg1, int _edx, int *arg2)
{
  if ((*arg2 == *(int *)(arg1 + 4)) && (arg2[1] == *(int *)(arg1 + 8))) {
    return 1;
  }
  return 0;
}

#pragma code_seg(".text$00683260")
undefined4  GetGZCLSID_00683260()
{
  return 0x67336285;
}

#pragma code_seg(".text$006832A0")
void __fastcall FUN_006832a0(int arg1, int _edx, int arg2, undefined4 *arg3)
{
  int i1;
  
  i1 = *(int *)(arg1 + 0xc) + arg2 * 0xc;
  *arg3 = *(undefined4 *)(*(int *)(arg1 + 0xc) + arg2 * 0xc);
  arg3[1] = *(undefined4 *)(i1 + 4);
  arg3[2] = *(undefined4 *)(i1 + 8);
  return;
}

#pragma code_seg(".text$006833A0")
void __fastcall FUN_006833a0(int arg1, int _edx, code *arg2, undefined4 arg3)
{
  int i1;
  int i2;
  
  i1 = *(int *)(arg1 + 0x10);
  for (i2 = *(int *)(arg1 + 0xc); i2 != i1; i2 = i2 + 0xc) {
    (*arg2)(i2,arg3);
  }
  return;
}

#pragma code_seg(".text$006833D0")
int __fastcall FUN_006833d0(int arg1)
{
  return (*(int *)(arg1 + 0x10) - *(int *)(arg1 + 0xc)) / 0xc;
}

#pragma code_seg(".text$006834C0")
void __fastcall FUN_006834c0(int arg1)
{
  *(undefined4 *)(arg1 + 0x18) = *(undefined4 *)(arg1 + 0xc);
  return;
}

#pragma code_seg(".text$00683F20")
void __fastcall FUN_00683f20(int arg1, int _edx, undefined4 *arg2)
{
  *(undefined4 *)(arg1 + 0xf4) = *arg2;
  *(undefined4 *)(arg1 + 0xf8) = arg2[1];
  *(undefined4 *)(arg1 + 0xfc) = arg2[2];
  return;
}

#pragma code_seg(".text$00684240")
undefined4 __fastcall FUN_00684240(undefined4 arg1, int _edx, byte arg2)
{
  FUN_00683e20();
  if ((arg2 & 1) != 0) {
    FUN_005e5620(arg1);
  }
  return arg1;
}
#pragma code_seg()
