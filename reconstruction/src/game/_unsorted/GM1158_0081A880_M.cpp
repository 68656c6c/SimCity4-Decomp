//@@block 00818DC0
typedef unsigned int undefined4;
undefined4 *  FUN_0081a880(undefined4 *arg1, int arg2, undefined4 *arg3);































struct S408_0081A880 { int A(undefined4, undefined4, void *); };
#pragma code_seg(".text$0081A880")
undefined4 *  FUN_0081a880(undefined4 *arg1, int arg2, undefined4 *arg3)
{
  int i1;
  undefined4 *pu2;
  undefined4 *pu3;
  undefined4 *pu4;
  
  i1 = (arg2 - (int)arg1) / 0x18;
  if (0 < i1) {
    pu3 = arg3 + 3;
    pu4 = arg1 + 3;
    pu2 = arg3;
    arg3 = (undefined4 *)i1;
    do {
      if (arg1 != pu2) {
        ((S408_0081A880 *)pu2)->A(*arg1,pu4[-2],&arg3);
      }
      if (pu4 != pu3) {
        ((S408_0081A880 *)pu3)->A(*pu4,pu4[1],&arg3);
      }
      arg1 = arg1 + 6;
      pu4 = pu4 + 6;
      pu2 = pu2 + 6;
      pu3 = pu3 + 6;
      arg3 = (undefined4 *)((int)arg3 + -1);
    } while (arg3 != (undefined4 *)0x0);
    return pu2;
  }
  return arg3;
}



























































