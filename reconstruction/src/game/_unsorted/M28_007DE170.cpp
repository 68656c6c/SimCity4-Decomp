void  FUN_007de170(int arg1, int arg2);
void  FUN_007de1b0(int arg1, int arg2);
void RZSTLFree(void *block);

#pragma code_seg(".text$007DE170")
void  FUN_007de170(int arg1, int arg2)
{
  for (; arg1 != arg2; arg1 = arg1 + 0x20) {
    if (*(int *)(arg1 + 0x10) != 0) {
      RZSTLFree((void *)*(int *)(arg1 + 0x10));
    }
    if (*(int *)(arg1 + 4) != 0) {
      RZSTLFree((void *)*(int *)(arg1 + 4));
    }
  }
  return;
}

#pragma code_seg(".text$007DE1B0")
void  FUN_007de1b0(int arg1, int arg2)
{
  for (; arg1 != arg2; arg1 = arg1 + 0x28) {
    if (*(int *)(arg1 + 0x10) != 0) {
      RZSTLFree((void *)*(int *)(arg1 + 0x10));
    }
    if (*(int *)(arg1 + 4) != 0) {
      RZSTLFree((void *)*(int *)(arg1 + 4));
    }
  }
  return;
}
#pragma code_seg()
