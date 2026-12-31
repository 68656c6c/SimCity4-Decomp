unsigned char __fastcall FUN_004de530(int arg1);
int * __fastcall FUN_004de7b0(int *arg1);
int FUN_004de330(...);
void *RZSTLAlloc(unsigned size);

#pragma code_seg(".text$004DE530")
unsigned char __fastcall FUN_004de530(int arg1)
{
  FUN_004de330();
  *(unsigned char *)(arg1 + 0x28) = 0;
  return 1;
}

#pragma code_seg(".text$004DE7B0")
int * __fastcall FUN_004de7b0(int *arg1)
{
  unsigned char *pu1;
  
  *arg1 = 0;
  pu1 = (unsigned char *)RZSTLAlloc(0x24);
  *arg1 = (int)pu1;
  arg1[1] = 0;
  *pu1 = 0;
  *(unsigned int *)(*arg1 + 4) = 0;
  *(int *)(*arg1 + 8) = *arg1;
  *(int *)(*arg1 + 0xc) = *arg1;
  return arg1;
}
#pragma code_seg()
