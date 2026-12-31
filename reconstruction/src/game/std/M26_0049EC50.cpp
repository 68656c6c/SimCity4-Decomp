void __fastcall FUN_0049ec50(int arg1, int _edx, unsigned int *arg2);

#pragma code_seg(".text$0049EC50")
void __fastcall FUN_0049ec50(int arg1, int _edx, unsigned int *arg2)
{
  unsigned int *pu1;
  unsigned int *pu2;
  int *pi3;
  
  pi3 = *(int **)(arg1 + 0xc);
  if (pi3 < *(int **)(arg1 + 0x1c)) {
    do {
      pu2 = (unsigned int *)*pi3;
      pu1 = pu2 + 0x20;
      for (; pu2 != pu1; pu2 = pu2 + 2) {
        if (pu2 != (unsigned int *)0x0) {
          *pu2 = *arg2;
          pu2[1] = arg2[1];
        }
      }
      pi3 = pi3 + 1;
    } while (pi3 < *(int **)(arg1 + 0x1c));
  }
  pu1 = *(unsigned int **)(arg1 + 0x10);
  for (pu2 = *(unsigned int **)(arg1 + 0x14); pu2 != pu1; pu2 = pu2 + 2) {
    if (pu2 != (unsigned int *)0x0) {
      *pu2 = *arg2;
      pu2[1] = arg2[1];
    }
  }
  return;
}
#pragma code_seg()
