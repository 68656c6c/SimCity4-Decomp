typedef unsigned int uint; typedef unsigned char byte;
int __fastcall FUN_0070fb30(int arg1, int _edx, uint arg2, int arg3, int arg4);
void __fastcall FUN_007108d0(int *arg1, int _edx, unsigned int arg2);
int * __fastcall FUN_00713620(int *arg1);
int FUN_0040daf0(...);
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);

#pragma code_seg(".text$0070FB30")
int __fastcall FUN_0070fb30(int arg1, int _edx, uint arg2, int arg3, int arg4)
{
  int i1;
  
  i1 = *(int *)(*(int *)(*(int *)(arg1 + 0x7c) + arg3 * 0xc) + arg4 * 4);
  while( true ) {
    if (i1 == 0) {
      return 0;
    }
    if (*(byte *)(i1 + 6) == arg2) break;
    i1 = *(int *)(i1 + 0x14);
  }
  return i1;
}

#pragma code_seg(".text$007108D0")
void __fastcall FUN_007108d0(int *arg1, int _edx, unsigned int arg2)
{
  int i1;
  
  i1 = *arg1;
  i1 = FUN_0040daf0(arg2,i1 + 4,i1 + 8,i1 + 0xc);
  if (i1 != 0) {
    RZSTLFree((void *)i1);
  }
  arg1[1] = arg1[1] + -1;
  return;
}

#pragma code_seg(".text$00713620")
int * __fastcall FUN_00713620(int *arg1)
{
  unsigned char *pu1;
  
  *arg1 = 0;
  pu1 = (unsigned char *)RZSTLAlloc(0x18);
  *arg1 = (int)pu1;
  arg1[1] = 0;
  *pu1 = 0;
  *(unsigned int *)(*arg1 + 4) = 0;
  *(int *)(*arg1 + 8) = *arg1;
  *(int *)(*arg1 + 0xc) = *arg1;
  return arg1;
}
#pragma code_seg()
