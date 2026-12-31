unsigned int *  FUN_00588b10(unsigned int *arg1, unsigned int *arg2, unsigned int *arg3);




























struct SL_00588B10 { void Init(unsigned int a, unsigned int b, void *c); };
#pragma code_seg(".text$00588B10")
unsigned int *  FUN_00588b10(unsigned int *arg1, unsigned int *arg2, unsigned int *arg3)
{
  unsigned int *pu1;
  unsigned int *pu2;
  
  pu1 = arg3;
  if (arg1 != arg2) {
    pu2 = arg1 + 3;
    do {
      if (pu1 != (unsigned int *)0x0) {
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










































