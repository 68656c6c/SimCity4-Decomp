typedef unsigned char byte;
int * __fastcall FUN_0065eaa0(int *arg1, int _edx, byte arg2);
void RZSTLFree(void *block);



































































struct T65EAA0 { void F65e740(int); };
#pragma code_seg(".text$0065EAA0")
int * __fastcall FUN_0065eaa0(int *arg1, int _edx, byte arg2)
{
  if (arg1[1] != 0) {
    ((T65EAA0 *)arg1)->F65e740(*(unsigned int *)(*arg1 + 4));
    *(int *)(*arg1 + 8) = *arg1;
    *(unsigned int *)(*arg1 + 4) = 0;
    *(int *)(*arg1 + 0xc) = *arg1;
    arg1[1] = 0;
  }
  if (*arg1 != 0) {
    RZSTLFree((void *)*arg1);
  }
  if ((arg2 & 1) != 0) {
    operator delete(arg1);
  }
  return arg1;
}














































































