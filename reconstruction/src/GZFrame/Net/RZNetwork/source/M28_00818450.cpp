typedef unsigned char byte;
void  FUN_00818450(int *arg1, int *arg2);
int FUN_0081aa00(...);
unsigned int __fastcall FUN_0081abc0(unsigned int arg1, int _edx, byte arg2);
unsigned int __fastcall FUN_0081d150(unsigned int arg1, int _edx, byte arg2);
int * __fastcall FUN_0081d200(int *arg1);
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
int FUN_00918c70(...);

#pragma code_seg(".text$00818450")
void  FUN_00818450(int *arg1, int *arg2)
{
  for (; arg1 != arg2; arg1 = arg1 + 6) {
    if (arg1[3] != 0) {
      RZSTLFree((void *)arg1[3]);
    }
    if (*arg1 != 0) {
      RZSTLFree((void *)*arg1);
    }
  }
  return;
}

#pragma code_seg(".text$0081ABC0")
unsigned int __fastcall FUN_0081abc0(unsigned int arg1, int _edx, byte arg2)
{
  FUN_0081aa00();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}

#pragma code_seg(".text$0081D150")
unsigned int __fastcall FUN_0081d150(unsigned int arg1, int _edx, byte arg2)
{
  FUN_00918c70();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}

#pragma code_seg(".text$0081D200")
int * __fastcall FUN_0081d200(int *arg1)
{
  unsigned char *pu1;
  
  *arg1 = 0;
  pu1 = (unsigned char *)RZSTLAlloc(0x38);
  *arg1 = (int)pu1;
  arg1[1] = 0;
  *pu1 = 0;
  *(unsigned int *)(*arg1 + 4) = 0;
  *(int *)(*arg1 + 8) = *arg1;
  *(int *)(*arg1 + 0xc) = *arg1;
  return arg1;
}
#pragma code_seg()
