//@@block 005BDE90
typedef unsigned int undefined4;
undefined4 *  FUN_005bde90(undefined4 *arg1, int arg2, undefined4 *arg3);
int FUN_00408a70(...);





























































struct S408a70_5bde90 { void FUN_00408a70(undefined4, undefined4, void*); };
#pragma code_seg(".text$005BDE90")
undefined4 *  FUN_005bde90(undefined4 *arg1, int arg2, undefined4 *arg3)
{
  int i1;
  undefined4 *pu2;
  undefined4 *pu3;
  undefined4 *pu4;
  
  i1 = (arg2 - (int)arg1) / 0x14;
  if (0 < i1) {
    pu4 = arg3 + 2;
    pu3 = arg1 + 2;
    pu2 = arg3;
    arg3 = (undefined4 *)i1;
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
      arg3 = (undefined4 *)((int)arg3 + -1);
    } while (arg3 != (undefined4 *)0x0);
    return pu2;
  }
  return arg3;
}


































































