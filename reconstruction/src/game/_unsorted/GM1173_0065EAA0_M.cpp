//@@block 0065EAA0
typedef unsigned char byte;
typedef unsigned int undefined4;
int * __fastcall FUN_0065eaa0(int *arg1, int _edx, byte arg2);
int FUN_005e5620(...);
int FUN_0090cf63(...);



































































struct T65EAA0 { void F65e740(int); };
#pragma code_seg(".text$0065EAA0")
int * __fastcall FUN_0065eaa0(int *arg1, int _edx, byte arg2)
{
  if (arg1[1] != 0) {
    ((T65EAA0 *)arg1)->F65e740(*(undefined4 *)(*arg1 + 4));
    *(int *)(*arg1 + 8) = *arg1;
    *(undefined4 *)(*arg1 + 4) = 0;
    *(int *)(*arg1 + 0xc) = *arg1;
    arg1[1] = 0;
  }
  if (*arg1 != 0) {
    FUN_0090cf63(*arg1);
  }
  if ((arg2 & 1) != 0) {
    FUN_005e5620(arg1);
  }
  return arg1;
}














































































