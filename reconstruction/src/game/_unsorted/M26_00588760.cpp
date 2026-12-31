void  FUN_00588760(int arg1, int arg2);
void  FUN_005887d0(int *arg1, int *arg2);
void  FUN_0058a2d0(int *arg1, int *arg2);
void  FUN_0058a300(int arg1, int arg2);
void RZSTLFree(void *block);

#pragma code_seg(".text$00588760")
void  FUN_00588760(int arg1, int arg2)
{
  for (; arg1 != arg2; arg1 = arg1 + 100) {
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
  }
  return;
}

#pragma code_seg(".text$005887D0")
void  FUN_005887d0(int *arg1, int *arg2)
{
  for (; arg1 != arg2; arg1 = arg1 + 7) {
    if (arg1[3] != 0) {
      RZSTLFree((void *)arg1[3]);
    }
    if (*arg1 != 0) {
      RZSTLFree((void *)*arg1);
    }
  }
  return;
}

#pragma code_seg(".text$0058A2D0")
void  FUN_0058a2d0(int *arg1, int *arg2)
{
  for (; arg1 != arg2; arg1 = arg1 + 0x1b) {
    if (*arg1 != 0) {
      RZSTLFree((void *)*arg1);
    }
  }
  return;
}

#pragma code_seg(".text$0058A300")
void  FUN_0058a300(int arg1, int arg2)
{
  for (; arg1 != arg2; arg1 = arg1 + 0x18) {
    if (*(int *)(arg1 + 4) != 0) {
      RZSTLFree((void *)*(int *)(arg1 + 4));
    }
  }
  return;
}
#pragma code_seg()
