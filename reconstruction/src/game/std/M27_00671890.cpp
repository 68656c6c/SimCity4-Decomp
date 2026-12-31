int * __fastcall FUN_00671890(int *arg1);
int __fastcall FUN_00676020(int arg1);
void __fastcall FUN_00676da0(int *arg1);
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);

#pragma code_seg(".text$00671890")
int * __fastcall FUN_00671890(int *arg1)
{
  unsigned char *pu1;
  
  *arg1 = 0;
  pu1 = (unsigned char *)RZSTLAlloc(0x28);
  *arg1 = (int)pu1;
  arg1[1] = 0;
  *pu1 = 0;
  *(unsigned int *)(*arg1 + 4) = 0;
  *(int *)(*arg1 + 8) = *arg1;
  *(int *)(*arg1 + 0xc) = *arg1;
  return arg1;
}

#pragma code_seg(".text$00676020")
int __fastcall FUN_00676020(int arg1)
{
  return arg1 + -0x98;
}

#pragma code_seg(".text$00676DA0")
void __fastcall FUN_00676da0(int *arg1)
{
  if (*arg1 != 0) {
    RZSTLFree((void *)*arg1);
  }
  return;
}
#pragma code_seg()
