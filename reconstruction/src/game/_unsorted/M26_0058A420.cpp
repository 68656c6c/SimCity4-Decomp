void __fastcall FUN_0058a420(int *arg1);
void __fastcall FUN_0058a630(int *arg1);
void __fastcall FUN_0058a880(int *arg1);
void RZSTLFree(void *block);

#pragma code_seg(".text$0058A420")
void __fastcall FUN_0058a420(int *arg1)
{
  int i1;
  int i2;
  
  i1 = arg1[1];
  for (i2 = *arg1; i2 != i1; i2 = i2 + 0x18) {
    if (*(int *)(i2 + 4) != 0) {
      RZSTLFree((void *)*(int *)(i2 + 4));
    }
  }
  if (*arg1 != 0) {
    RZSTLFree((void *)*arg1);
  }
  return;
}

#pragma code_seg(".text$0058A630")
void __fastcall FUN_0058a630(int *arg1)
{
  int *pi1;
  int *pi2;
  
  pi1 = (int *)arg1[1];
  for (pi2 = (int *)*arg1; pi2 != pi1; pi2 = pi2 + 0x1b) {
    if (*pi2 != 0) {
      RZSTLFree((void *)*pi2);
    }
  }
  if (*arg1 != 0) {
    RZSTLFree((void *)*arg1);
  }
  return;
}

#pragma code_seg(".text$0058A880")
void __fastcall FUN_0058a880(int *arg1)
{
  int i1;
  int i2;
  
  i1 = arg1[1];
  for (i2 = *arg1; i2 != i1; i2 = i2 + 0x10) {
    if (*(int *)(i2 + 4) != 0) {
      RZSTLFree((void *)*(int *)(i2 + 4));
    }
  }
  if (*arg1 != 0) {
    RZSTLFree((void *)*arg1);
  }
  return;
}
#pragma code_seg()
