void __fastcall FUN_00586700(int arg1);

#pragma code_seg(".text$00586700")
void __fastcall FUN_00586700(int arg1)
{
  unsigned int *pu1;
  unsigned int *pu2;
  
  pu1 = (unsigned int *)(*(unsigned int **)(arg1 + 0x14))[1];
  for (pu2 = (unsigned int *)**(unsigned int **)(arg1 + 0x14); pu2 != pu1;
      pu2 = pu2 + 1) {
    *pu2 = 0;
  }
  return;
}
#pragma code_seg()
