typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
unsigned int __fastcall FUN_006efa20(int arg1);
unsigned int __fastcall FUN_006efa30(int arg1);
unsigned int __fastcall FUN_006efa50(int arg1);
void  FUN_006efa70();
void  FUN_006efa80();
void  FUN_006efa90();
void  FUN_006efaa0();
unsigned int  FUN_006f00d0();
unsigned int  FUN_006f0d70();
unsigned int __fastcall FUN_006f0d80(int *arg1, int _edx, uint arg2, int *arg3);
unsigned int  FUN_006f0e00();
unsigned int  GetRequesterSatisfactionId_006F0E20();
int __fastcall FUN_006f0ea0(int *arg1);
/* WARNING: Removing unreachable block (ram,0x006f0fc5) */ void __fastcall FUN_006f0ec0(int arg1, int _edx, int arg2);
void __fastcall ShowSignsAndLabels_006F1210(int arg1, int _edx, char arg2);
void __fastcall FUN_006f1430(int *arg1);
void __fastcall FUN_006f1450(int *arg1, int _edx, uint arg2);
void  FUN_006f1570(int arg1, unsigned int *arg2, unsigned int *arg3);
void  FUN_006f15c0(int arg1, unsigned int *arg2, unsigned int *arg3);
unsigned int __fastcall FUN_006f1620(int arg1, int _edx, int *arg2, int arg3);
bool __fastcall FUN_006f1930(int arg1, int _edx, int *arg2);
void  FUN_006f1ea0(int *arg1, int *arg2);
void RZSTLFree(void *block);
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43cf4;
extern unsigned char DAT_00b43d08;
extern unsigned char DAT_00b43d0c;
extern unsigned char DAT_00b43d10;
extern unsigned char DAT_00b43d14;
extern unsigned char DAT_00b43d68;
extern unsigned char DAT_00b4a5b8;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00ab288c;
extern unsigned char PTR_FUN_00ab28a4;
extern unsigned char PTR_FUN_00ab28b8;
extern unsigned char PTR_FUN_00ab2998;
extern unsigned char PTR_FUN_00ab29b0;
extern unsigned char PTR_PTR_00a80784;

void  FUN_006efa70();
void  FUN_006efa80();
void  FUN_006efa90();
void  FUN_006efaa0();
unsigned int  FUN_006f00d0();
unsigned int __fastcall FUN_006f0d80(int *arg1, int _edx, uint arg2, int *arg3);
int __fastcall FUN_006f0ea0(int *arg1);
/* WARNING: Removing unreachable block (ram,0x006f0fc5) */ void __fastcall FUN_006f0ec0(int arg1, int _edx, int arg2);
void __fastcall ShowSignsAndLabels_006F1210(int arg1, int _edx, char arg2);
void __fastcall FUN_006f1450(int *arg1, int _edx, uint arg2);
void  FUN_006f1570(int arg1, unsigned int *arg2, unsigned int *arg3);
void  FUN_006f15c0(int arg1, unsigned int *arg2, unsigned int *arg3);
unsigned int __fastcall FUN_006f1620(int arg1, int _edx, int *arg2, int arg3);
bool __fastcall FUN_006f1930(int arg1, int _edx, int *arg2);
void  FUN_006f1ea0(int *arg1, int *arg2);

class cSC4PowerSimulator_006EFA10
{
public:
  uint GetPowerPoleCount();
  uint GetDistressedPowerPlantCount();
  void *GetStrikeEfficiencyPercent();

  char unknown_0x000[0x2b8];
  uint powerPoleCount;
  char unknown_0x2bc[0x54];
  uint distressedPowerPlantCount;
  char unknown_0x314[0x58];
  unsigned int strikeEfficiencyPercent;
};

#pragma code_seg(".text$006EFA10")
uint cSC4PowerSimulator_006EFA10::GetPowerPoleCount()
{
  return powerPoleCount;
}

#pragma code_seg(".text$006EFA20")
unsigned int __fastcall FUN_006efa20(int arg1)
{
  return *(unsigned int *)(arg1 + 0x308);
}

#pragma code_seg(".text$006EFA30")
unsigned int __fastcall FUN_006efa30(int arg1)
{
  return *(unsigned int *)(arg1 + 0x30c);
}

#pragma code_seg(".text$006EFA40")
uint cSC4PowerSimulator_006EFA10::GetDistressedPowerPlantCount()
{
  return distressedPowerPlantCount;
}

#pragma code_seg(".text$006EFA50")
unsigned int __fastcall FUN_006efa50(int arg1)
{
  return *(unsigned int *)(arg1 + 0x80);
}

#pragma code_seg(".text$006EFA60")
void *cSC4PowerSimulator_006EFA10::GetStrikeEfficiencyPercent()
{
  return &strikeEfficiencyPercent;
}

#pragma code_seg(".text$006F0D70")
unsigned int  FUN_006f0d70()
{
  return 0x89c48f47;
}

#pragma code_seg(".text$006F0E00")
unsigned int  FUN_006f0e00()
{
  return 0x89c49986;
}

#pragma code_seg(".text$006F0E20")
unsigned int  GetRequesterSatisfactionId_006F0E20()
{
  return 0x49a1e995;
}

#pragma code_seg(".text$006F1430")
void __fastcall FUN_006f1430(int *arg1)
{
  int *pi1;
  int i2;
  int *pi3;
  
  pi1 = *(int **)(*arg1 + 4);
  i2 = *pi1;
  pi3 = (int *)pi1[1];
  *pi3 = i2;
  *(int **)(i2 + 4) = pi3;
  RZSTLFree(pi1);
  return;
}
#pragma code_seg()
