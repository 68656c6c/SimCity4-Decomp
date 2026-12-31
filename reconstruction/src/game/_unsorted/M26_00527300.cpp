void __fastcall FUN_00527300(int *arg1);
void *RZSTLAlloc(unsigned size);

#pragma code_seg(".text$00527300")
void __fastcall FUN_00527300(int *arg1)
{
  int i1;
  
  *arg1 = 0;
  i1 = (int)RZSTLAlloc(0x14);
  *(int *)i1 = i1;
  *(int *)(i1 + 4) = i1;
  *arg1 = i1;
  return;
}
#pragma code_seg()
