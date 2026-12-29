typedef unsigned int undefined4;
void __fastcall FUN_00586700(int arg1);

#pragma code_seg(".text$00586700")
void __fastcall FUN_00586700(int arg1)
{
  undefined4 *pu1;
  undefined4 *pu2;
  
  pu1 = (undefined4 *)(*(undefined4 **)(arg1 + 0x14))[1];
  for (pu2 = (undefined4 *)**(undefined4 **)(arg1 + 0x14); pu2 != pu1;
      pu2 = pu2 + 1) {
    *pu2 = 0;
  }
  return;
}
#pragma code_seg()
