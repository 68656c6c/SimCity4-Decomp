void __fastcall FUN_007b6fd0(int *arg1);
void *RZSTLAlloc(unsigned size);

#pragma code_seg(".text$007B6FD0")
void __fastcall FUN_007b6fd0(int *arg1)
{
  int i1;
  
  *arg1 = 0;
  i1 = (int)RZSTLAlloc(0x1c);
  *(int *)i1 = i1;
  *(int *)(i1 + 4) = i1;
  *arg1 = i1;
  return;
}
#pragma code_seg()
