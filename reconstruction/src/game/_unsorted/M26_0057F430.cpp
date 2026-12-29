typedef unsigned int undefined4;
int __fastcall FUN_0057f430(int arg1);
undefined4 __fastcall FUN_0057f440(int arg1);

#pragma code_seg(".text$0057F430")
int __fastcall FUN_0057f430(int arg1)
{
  if (*(int *)(arg1 + 0x28) != 0) {
    return *(int *)(arg1 + 0x28) + 8;
  }
  return 0;
}

#pragma code_seg(".text$0057F440")
undefined4 __fastcall FUN_0057f440(int arg1)
{
  undefined4 u1;
  
  u1 = 2;
  switch(*(undefined4 *)(arg1 + 0x24)) {
  case 0:
    return 0;
  case 1:
    return 2;
  case 2:
  case 3:
    return 1;
  case 4:
    u1 = 3;
  }
  return u1;
}
#pragma code_seg()
