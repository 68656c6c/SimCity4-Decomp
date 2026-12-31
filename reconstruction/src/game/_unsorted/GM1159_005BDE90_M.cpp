unsigned int *  FUN_005bde90(unsigned int *arg1, int arg2, unsigned int *arg3);
int FUN_00408a70(...);





























































struct S408a70_5bde90 { void FUN_00408a70(unsigned int, unsigned int, void*); };
#pragma code_seg(".text$005BDE90")
unsigned int *  FUN_005bde90(unsigned int *arg1, int arg2, unsigned int *arg3)
{
  int i1;
  unsigned int *pu2;
  unsigned int *pu3;
  unsigned int *pu4;
  
  i1 = (arg2 - (int)arg1) / 0x14;
  if (0 < i1) {
    pu4 = arg3 + 2;
    pu3 = arg1 + 2;
    pu2 = arg3;
    arg3 = (unsigned int *)i1;
    do {
      *pu2 = *arg1;
      pu4[-1] = pu3[-1];
      if (pu3 != pu4) {
        ((S408a70_5bde90*)pu4)->FUN_00408a70(*pu3,pu3[1],&arg3);
      }
      arg1 = arg1 + 5;
      pu3 = pu3 + 5;
      pu2 = pu2 + 5;
      pu4 = pu4 + 5;
      arg3 = (unsigned int *)((int)arg3 + -1);
    } while (arg3 != (unsigned int *)0x0);
    return pu2;
  }
  return arg3;
}


































































