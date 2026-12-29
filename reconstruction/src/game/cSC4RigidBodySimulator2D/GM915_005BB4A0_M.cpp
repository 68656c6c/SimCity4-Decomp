//@@block 005BB4A0
typedef unsigned int uint;
typedef unsigned int undefined4;
void __fastcall FUN_005bb4a0(int arg1);
int FUN_0090cf63(...);




#pragma code_seg(".text$005BB4A0")
struct S5BB4A0 { int pad0; undefined4 **b; undefined4 **e; int pad1; int cnt; };
void __fastcall FUN_005bb4a0(S5BB4A0 *arg1)
{
  undefined4 *pu1;
  undefined4 *pu2;
  uint u3;
  
  for (u3 = 0; u3 < (uint)(arg1->e - arg1->b); u3++) {
      pu2 = arg1->b[u3];
      while (pu2 != (undefined4 *)0x0) {
        pu1 = (undefined4 *)*pu2;
        if (pu2[8] != 0) {
          FUN_0090cf63(pu2[8]);
        }
        if (pu2[5] != 0) {
          FUN_0090cf63(pu2[5]);
        }
        if (pu2[2] != 0) {
          FUN_0090cf63(pu2[2]);
        }
        FUN_0090cf63(pu2);
        pu2 = pu1;
      }
      arg1->b[u3] = 0;
  }
  arg1->cnt = 0;
  return;
}



























































































































