typedef unsigned char undefined1;
typedef unsigned int undefined4;
int * __fastcall FUN_00671890(int *arg1);
int __fastcall FUN_00676020(int arg1);
void __fastcall FUN_00676da0(int *arg1);
int FUN_0090cf54(...);
int FUN_0090cf63(...);

#pragma code_seg(".text$00671890")
int * __fastcall FUN_00671890(int *arg1)
{
  undefined1 *pu1;
  
  *arg1 = 0;
  pu1 = (undefined1 *)FUN_0090cf54(0x28);
  *arg1 = (int)pu1;
  arg1[1] = 0;
  *pu1 = 0;
  *(undefined4 *)(*arg1 + 4) = 0;
  *(int *)(*arg1 + 8) = *arg1;
  *(int *)(*arg1 + 0xc) = *arg1;
  return arg1;
}

#pragma code_seg(".text$00676020")
int __fastcall FUN_00676020(int arg1)
{
  return arg1 + -0x98;
}

#pragma code_seg(".text$00676DA0")
void __fastcall FUN_00676da0(int *arg1)
{
  if (*arg1 != 0) {
    FUN_0090cf63(*arg1);
  }
  return;
}
#pragma code_seg()
