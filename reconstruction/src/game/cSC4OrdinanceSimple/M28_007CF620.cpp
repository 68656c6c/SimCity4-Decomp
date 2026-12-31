void  FUN_007cf620(int *arg1, int *arg2);
unsigned char __fastcall FUN_007d2a10(int arg1);
void  FUN_007d2a50(unsigned int *arg1, unsigned int *arg2, unsigned int *arg3);
void RZSTLFree(void *block);

#pragma code_seg(".text$007CF620")
void  FUN_007cf620(int *arg1, int *arg2)
{
  for (; arg1 != arg2; arg1 = arg1 + 9) {
    if (arg1[6] != 0) {
      RZSTLFree((void *)arg1[6]);
    }
    if (arg1[3] != 0) {
      RZSTLFree((void *)arg1[3]);
    }
    if (*arg1 != 0) {
      RZSTLFree((void *)*arg1);
    }
  }
  return;
}

#pragma code_seg(".text$007D2A10")
unsigned char __fastcall FUN_007d2a10(int arg1)
{
  return *(unsigned char *)(arg1 + 0x90);
}

#pragma code_seg(".text$007D2A50")
void  FUN_007d2a50(unsigned int *arg1, unsigned int *arg2, unsigned int *arg3)
{
  for (; arg1 != arg2; arg1 = arg1 + 4) {
    *arg1 = *arg3;
    arg1[1] = arg3[1];
    arg1[2] = arg3[2];
    arg1[3] = arg3[3];
  }
  return;
}
#pragma code_seg()
