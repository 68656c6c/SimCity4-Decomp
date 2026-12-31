void  FUN_00587ee0(int arg1, int arg2);
void __fastcall FUN_00587f20(int arg1);
void RZSTLFree(void *block);

#pragma code_seg(".text$00587EE0")
void  FUN_00587ee0(int arg1, int arg2)
{
  for (; arg1 != arg2; arg1 = arg1 + 0x28) {
    if (*(int *)(arg1 + 0x14) != 0) {
      RZSTLFree((void *)*(int *)(arg1 + 0x14));
    }
    if (*(int *)(arg1 + 8) != 0) {
      RZSTLFree((void *)*(int *)(arg1 + 8));
    }
  }
  return;
}

#pragma code_seg(".text$00587F20")
void __fastcall FUN_00587f20(int arg1)
{
  if (*(int *)(arg1 + 4) != 0) {
    RZSTLFree((void *)*(int *)(arg1 + 4));
  }
  return;
}
#pragma code_seg()
