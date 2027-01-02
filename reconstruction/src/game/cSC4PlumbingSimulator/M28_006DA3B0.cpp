unsigned int  FUN_006da3b0();
unsigned int __fastcall GetWaterProduction(int arg1, int _edx, int arg2);

#pragma code_seg(".text$006DA3B0")
unsigned int  FUN_006da3b0()
{
  return 0x990c075;
}

#pragma code_seg(".text$006DAD80")
unsigned int __fastcall GetWaterProduction(int arg1, int _edx, int arg2)
{
  unsigned int *pu1;
  
  pu1 = (unsigned int *)**(unsigned int **)(arg1 + 0xbc);
  while( true ) {
    if (pu1 == *(unsigned int **)(arg1 + 0xbc)) {
      return 0;
    }
    if (pu1[0xd] == arg2) break;
    pu1 = (unsigned int *)*pu1;
  }
  return pu1[10];
}
#pragma code_seg()
