void __fastcall FUN_00479760(int *arg1);
bool __fastcall FUN_0047a870(int arg1, int _edx, int arg2);
void __fastcall FUN_0047a8f0(int arg1, int _edx, int arg2, int arg3, int arg4, float *arg5, float *arg6);
void RZSTLFree(void *block);

#pragma code_seg(".text$00479760")
void __fastcall FUN_00479760(int *arg1)
{
  int i1;
  int i2;
  
  i1 = arg1[1];
  for (i2 = *arg1; i2 != i1; i2 = i2 + 0x34) {
    if (*(int *)(i2 + 0x28) != 0) {
      RZSTLFree((void *)*(int *)(i2 + 0x28));
    }
  }
  if (*arg1 != 0) {
    RZSTLFree((void *)*arg1);
  }
  return;
}

#pragma code_seg(".text$0047A870")
bool __fastcall FUN_0047a870(int arg1, int _edx, int arg2)
{
  return *(int *)(arg1 + 0x164) == arg2;
}

#pragma code_seg(".text$0047A8F0")
void __fastcall FUN_0047a8f0(int arg1, int _edx, int arg2, int arg3, int arg4, float *arg5, float *arg6)
{
  *arg5 = (float)arg3 * *(float *)(arg1 + 0x1ac);
  *arg6 = (float)arg4 * *(float *)(arg1 + 0x1ac);
  *arg5 = *arg5 - *(float *)(arg2 + 4);
  *arg6 = *arg6 - *(float *)(arg2 + 0xc);
  return;
}
#pragma code_seg()
