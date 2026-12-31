void __fastcall FUN_005db590(int *arg1);
unsigned int __fastcall FUN_005dc950(int *arg1, int _edx, int *arg2);
void __fastcall FUN_005ded60(int arg1, int _edx, unsigned int *arg2, unsigned int *arg3);
void __fastcall FUN_005dee30(int arg1, int _edx, unsigned int *arg2);
void __fastcall FUN_005dee70(int arg1, int _edx, unsigned int *arg2);
void RZSTLFree(void *block);

#pragma code_seg(".text$005DB590")
void __fastcall FUN_005db590(int *arg1)
{
  int *pi1;
  int *pi2;
  
  pi1 = (int *)arg1[1];
  for (pi2 = (int *)*arg1; pi2 != pi1; pi2 = pi2 + 5) {
    if (*pi2 != 0) {
      RZSTLFree((void *)*pi2);
    }
  }
  if (*arg1 != 0) {
    RZSTLFree((void *)*arg1);
  }
  return;
}

#pragma code_seg(".text$005DC950")
unsigned int __fastcall FUN_005dc950(int *arg1, int _edx, int *arg2)
{
  if ((((*arg1 == *arg2) && (arg1[1] == arg2[1])) && (arg1[2] == arg2[2])) &&
     (arg1[3] == arg2[3])) {
    return 1;
  }
  return 0;
}

#pragma code_seg(".text$005DED60")
void __fastcall FUN_005ded60(int arg1, int _edx, unsigned int *arg2, unsigned int *arg3)
{
  *arg2 = *(unsigned int *)(arg1 + 0x34);
  arg2[1] = *(unsigned int *)(arg1 + 0x38);
  arg2[2] = *(unsigned int *)(arg1 + 0x3c);
  *arg3 = *(unsigned int *)(arg1 + 0x40);
  arg3[1] = *(unsigned int *)(arg1 + 0x44);
  arg3[2] = *(unsigned int *)(arg1 + 0x48);
  return;
}

#pragma code_seg(".text$005DEE30")
void __fastcall FUN_005dee30(int arg1, int _edx, unsigned int *arg2)
{
  arg2[3] = *(unsigned int *)(arg1 + -0x94);
  arg2[4] = *(unsigned int *)(arg1 + -0x90);
  arg2[5] = *(unsigned int *)(arg1 + -0x8c);
  *arg2 = *(unsigned int *)(arg1 + -0xa0);
  arg2[1] = *(unsigned int *)(arg1 + -0x9c);
  arg2[2] = *(unsigned int *)(arg1 + -0x98);
  return;
}

#pragma code_seg(".text$005DEE70")
void __fastcall FUN_005dee70(int arg1, int _edx, unsigned int *arg2)
{
  if (*(unsigned int **)(arg1 + -0xa4) != (unsigned int *)0x0) {
    *arg2 = *(unsigned int *)**(unsigned int **)(arg1 + -0xa4);
    return;
  }
  *arg2 = *(unsigned int *)(arg1 + -0xb8);
  return;
}
#pragma code_seg()
