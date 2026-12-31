typedef unsigned int uint;
void __fastcall FUN_005bb4a0(int arg1);
void RZSTLFree(void *block);




#pragma code_seg(".text$005BB4A0")
struct S5BB4A0 { int pad0; unsigned int **b; unsigned int **e; int pad1; int cnt; };
void __fastcall FUN_005bb4a0(S5BB4A0 *arg1)
{
  unsigned int *pu1;
  unsigned int *pu2;
  uint u3;
  
  for (u3 = 0; u3 < (uint)(arg1->e - arg1->b); u3++) {
      pu2 = arg1->b[u3];
      while (pu2 != (unsigned int *)0x0) {
        pu1 = (unsigned int *)*pu2;
        if (pu2[8] != 0) {
          RZSTLFree((void *)pu2[8]);
        }
        if (pu2[5] != 0) {
          RZSTLFree((void *)pu2[5]);
        }
        if (pu2[2] != 0) {
          RZSTLFree((void *)pu2[2]);
        }
        RZSTLFree(pu2);
        pu2 = pu1;
      }
      arg1->b[u3] = 0;
  }
  arg1->cnt = 0;
  return;
}



























































































































