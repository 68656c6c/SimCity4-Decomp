void __fastcall FUN_00583130(int arg1);
void RZSTLFree(void *block);

#pragma code_seg(".text$00583130")
void __fastcall FUN_00583130(int arg1)
{
  if (*(int *)(arg1 + 0x40) != 0) {
    RZSTLFree((void *)*(int *)(arg1 + 0x40));
  }
  if (*(int *)(arg1 + 0x34) != 0) {
    RZSTLFree((void *)*(int *)(arg1 + 0x34));
  }
  if (*(int *)(arg1 + 0x28) != 0) {
    RZSTLFree((void *)*(int *)(arg1 + 0x28));
  }
  if (*(int *)(arg1 + 0x1c) != 0) {
    RZSTLFree((void *)*(int *)(arg1 + 0x1c));
  }
  if (*(int *)(arg1 + 0x10) != 0) {
    RZSTLFree((void *)*(int *)(arg1 + 0x10));
  }
  return;
}
#pragma code_seg()
