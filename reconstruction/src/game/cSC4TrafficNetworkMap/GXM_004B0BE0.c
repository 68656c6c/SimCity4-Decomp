typedef unsigned int uint;
typedef long long longlong;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void __fastcall FUN_004b0be0(unsigned int *self, int _edx, int *param_2);
uint FUN_0090cf54();

/* mac: cSC4TrafficNetworkMap::UpdateNetworkOccupancyInfo (mac 001e882c, fp) */






/* mac: cSC4TrafficNetworkMap::DoAnimationTick (mac 001e8a0a, fp) */


















/* mac: cSC4TrafficNetworkMap::SwitchStoplightStates (mac 001e9b00, fp) */






#pragma code_seg(".text$004B0BE0")
void __fastcall FUN_004b0be0(unsigned int *self, int _edx, int *param_2)
{
  int iVar1;
  unsigned int *puVar2;
  int *piVar3;
  
  iVar1 = *(int *)*self;
  piVar3 = (int *)FUN_0090cf54(0xc);
  if (piVar3 + 2 != (int *)0x0) {
    piVar3[2] = *param_2;
  }
  puVar2 = *(unsigned int **)(iVar1 + 4);
  *piVar3 = iVar1;
  piVar3[1] = (int)puVar2;
  *puVar2 = piVar3;
  *(int **)(iVar1 + 4) = piVar3;
  return;
}







































































