typedef unsigned int undefined4;
undefined4  FUN_006da3b0();
undefined4 __fastcall FUN_006dad80(int arg1, int _edx, int arg2);

#pragma code_seg(".text$006DA3B0")
undefined4  FUN_006da3b0()
{
  return 0x990c075;
}

#pragma code_seg(".text$006DAD80")
undefined4 __fastcall FUN_006dad80(int arg1, int _edx, int arg2)
{
  undefined4 *pu1;
  
  pu1 = (undefined4 *)**(undefined4 **)(arg1 + 0xbc);
  while( true ) {
    if (pu1 == *(undefined4 **)(arg1 + 0xbc)) {
      return 0;
    }
    if (pu1[0xd] == arg2) break;
    pu1 = (undefined4 *)*pu1;
  }
  return pu1[10];
}
#pragma code_seg()
