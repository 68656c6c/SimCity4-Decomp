typedef unsigned int uint;
typedef long long longlong;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void __fastcall AddParticle_005B9F80(int self, int _edx, int param_2);
uint FUN_0090cf54();
















#pragma code_seg(".text$005B9F80")
void __fastcall AddParticle_005B9F80(int self, int _edx, int param_2)
{
  int iVar1;
  unsigned int *puVar2;
  int *piVar3;
  
  iVar1 = *(int *)(self + 0x10);
  piVar3 = (int *)FUN_0090cf54(0xc);
  if (piVar3 + 2 != (int *)0x0) {
    piVar3[2] = param_2;
  }
  puVar2 = *(unsigned int **)(iVar1 + 4);
  *piVar3 = iVar1;
  piVar3[1] = (int)puVar2;
  *puVar2 = piVar3;
  *(int **)(iVar1 + 4) = piVar3;
  *(int *)(self + 0x14) = *(int *)(self + 0x14) + 1;
  return;
}






/* mac: cSC4RigidBodySimulator2D::TestForCollision (mac 004baee0, fp) */



/* mac: cSC4RigidBodySimulator2D::ResolveCollision (mac 004bb99a, fp) */



/* mac: cSC4RigidBodySimulator2D::CheckAgainstInfiniteMassObjects (mac 004bbd0a, fp) */






























/* mac: cSC4RigidBodySimulator2D::RemoveObject (mac 004bb942, fp) */















































