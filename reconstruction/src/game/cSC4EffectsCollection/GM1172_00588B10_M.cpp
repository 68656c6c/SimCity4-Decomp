//@@block 00588B10
typedef unsigned int undefined4;
undefined4 *  FUN_00588b10(undefined4 *arg1, undefined4 *arg2, undefined4 *arg3);




























struct SL_00588B10 { void Init(undefined4 a, undefined4 b, void *c); };
#pragma code_seg(".text$00588B10")
undefined4 *  FUN_00588b10(undefined4 *arg1, undefined4 *arg2, undefined4 *arg3)
{
  undefined4 *pu1;
  undefined4 *pu2;
  
  pu1 = arg3;
  if (arg1 != arg2) {
    pu2 = arg1 + 3;
    do {
      if (pu1 != (undefined4 *)0x0) {
        *pu1 = 0;
        pu1[1] = 0;
        pu1[2] = 0;
        ((SL_00588B10 *)pu1)->Init(*arg1,pu2[-2],&arg3);
        pu1[3] = *pu2;
        pu1[4] = pu2[1];
      }
      arg1 = arg1 + 5;
      pu2 = pu2 + 5;
      pu1 = pu1 + 5;
    } while (arg1 != arg2);
  }
  return pu1;
}










































