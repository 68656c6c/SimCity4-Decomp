typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
void __fastcall PositionToCell_006EAC40(int arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int *arg4, unsigned int *arg5);
void __fastcall CellToPosition_006EAC90(int arg1, int _edx, int arg2, int arg3, float *arg4, float *arg5);
void  FUN_006eacd0(unsigned int arg1, unsigned int arg2, unsigned int *arg3, unsigned int *arg4);
void __fastcall FUN_006ead70(int arg1, int _edx, uint arg2, uint arg3, int *arg4);
void __fastcall FUN_006eae20(int arg1, int _edx, uint *arg2);
void __fastcall FUN_006eaed0(int arg1);
void __fastcall FUN_006eafd0(int arg1, int _edx, unsigned int *arg2);
void __fastcall FUN_006eb020(int arg1, int _edx, unsigned int *arg2);
void __fastcall IsPowered_006EB070(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void __fastcall IsWired_006EB0A0(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
unsigned int  GetOccupantPowerConsumed_006EB0D0(int *arg1);
void  GetOccupantMaxPowerProduced_006EB110(int *arg1, unsigned int arg2);
void  FUN_006eb130(unsigned int *arg1);
unsigned int __fastcall FUN_006eb140(int arg1);
int __fastcall GetStrikeLength_006EB150(int arg1);
int __fastcall FUN_006eb190(int *arg1);
unsigned int __fastcall FUN_006eb1c0(int *arg1, int _edx, int *arg2);
void __fastcall FUN_006eb230(int arg1, int _edx, unsigned int *arg2);
void  FUN_006eb280(int *arg1, int *arg2, unsigned int arg3);
unsigned int  GetMonthlyPowerGenerationCost_006EB2F0(int *arg1);
unsigned int  IsOccupantPowered_006EB3D0(unsigned int arg1);
unsigned int  GetOccupantPowerProduced_006EB420(int *arg1, unsigned int *arg2);
unsigned int __fastcall FUN_006eb490(int arg1);
unsigned int  GetPowerPlantFundingPercentage_006EB520(int *arg1);
unsigned int __fastcall FUN_006eb6a0(int arg1, int _edx, int *arg2);
void __fastcall FUN_006ec3f0(int arg1, int _edx, float *arg2);
extern unsigned char DAT_00b207e4;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43d08;
extern unsigned char DAT_00b43d64;
extern unsigned char DAT_00b43d90;
extern unsigned char DAT_00b4a5b0;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00ab288c;
extern unsigned char PTR_FUN_00ab28a4;
extern unsigned char PTR_FUN_00ab28b8;
extern unsigned char PTR_PTR_00a80784;
extern unsigned char PTR_PTR_00a81174;

void __fastcall PositionToCell_006EAC40(int arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int *arg4, unsigned int *arg5);
void __fastcall CellToPosition_006EAC90(int arg1, int _edx, int arg2, int arg3, float *arg4, float *arg5);
void  FUN_006eacd0(unsigned int arg1, unsigned int arg2, unsigned int *arg3, unsigned int *arg4);
void __fastcall FUN_006ead70(int arg1, int _edx, uint arg2, uint arg3, int *arg4);
void __fastcall FUN_006eae20(int arg1, int _edx, uint *arg2);
void __fastcall FUN_006eaed0(int arg1);
void __fastcall FUN_006eafd0(int arg1, int _edx, unsigned int *arg2);
void __fastcall FUN_006eb020(int arg1, int _edx, unsigned int *arg2);
void __fastcall IsPowered_006EB070(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void __fastcall IsWired_006EB0A0(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
unsigned int  GetOccupantPowerConsumed_006EB0D0(int *arg1);
void  GetOccupantMaxPowerProduced_006EB110(int *arg1, unsigned int arg2);
void  FUN_006eb130(unsigned int *arg1);
int __fastcall GetStrikeLength_006EB150(int arg1);
int __fastcall FUN_006eb190(int *arg1);
unsigned int __fastcall FUN_006eb1c0(int *arg1, int _edx, int *arg2);
void __fastcall FUN_006eb230(int arg1, int _edx, unsigned int *arg2);
void  FUN_006eb280(int *arg1, int *arg2, unsigned int arg3);
unsigned int  GetMonthlyPowerGenerationCost_006EB2F0(int *arg1);
unsigned int  IsOccupantPowered_006EB3D0(unsigned int arg1);
unsigned int  GetOccupantPowerProduced_006EB420(int *arg1, unsigned int *arg2);
unsigned int __fastcall FUN_006eb490(int arg1);
unsigned int  GetPowerPlantFundingPercentage_006EB520(int *arg1);
unsigned int __fastcall FUN_006eb6a0(int arg1, int _edx, int *arg2);
void __fastcall FUN_006ec3f0(int arg1, int _edx, float *arg2);

struct ConsumptionColumn
{
  short *cells;
  short *cellsEnd;
  short *cellsLimit;
};

class cSC4PowerSimulator_006EACF0
{
public:
  int GetAnnualConsumption();
  int GetAnnualConsumptionByPowerType(int powerType);
  void GetMonthlyConsumptionMapPtr(ConsumptionColumn ***map);
  void GetSupplyValueMapPtr(void **map);
  int GetMonthlyConsumption(int x, int z);
  int GetPowerPlantCount();
  int GetPowerPlantCount(int powerType);

  char unknown_0x000[0x80];
  void *supplyValueMap;
  ConsumptionColumn *monthlyConsumption;
  char unknown_0x088[0x1e8];
  int annualConsumption[10];
  char unknown_0x298[0x44];
  int powerPlantCount;
  int powerPlantCountByType[10];
};

#pragma code_seg(".text$006EACF0")
int cSC4PowerSimulator_006EACF0::GetAnnualConsumption()
{
  return annualConsumption[9] + annualConsumption[8] + annualConsumption[7] +
         annualConsumption[6] + annualConsumption[5] + annualConsumption[4] +
         annualConsumption[3] + annualConsumption[2] + annualConsumption[1] +
         annualConsumption[0];
}

#pragma code_seg(".text$006EAD30")
int cSC4PowerSimulator_006EACF0::GetAnnualConsumptionByPowerType(int powerType)
{
  return annualConsumption[powerType];
}

#pragma code_seg(".text$006EAD40")
void cSC4PowerSimulator_006EACF0::GetMonthlyConsumptionMapPtr(ConsumptionColumn ***map)
{
  *map = &monthlyConsumption;
}

#pragma code_seg(".text$006EAD60")
void cSC4PowerSimulator_006EACF0::GetSupplyValueMapPtr(void **map)
{
  *map = supplyValueMap;
}

#pragma code_seg(".text$006EB140")
unsigned int __fastcall FUN_006eb140(int arg1)
{
  return *(unsigned int *)(arg1 + 0x334);
}

#pragma code_seg(".text$006EBA10")
int cSC4PowerSimulator_006EACF0::GetMonthlyConsumption(int x, int z)
{
  return monthlyConsumption[x].cells[z];
}

#pragma code_seg(".text$006EF9F0")
int cSC4PowerSimulator_006EACF0::GetPowerPlantCount()
{
  return powerPlantCount;
}

#pragma code_seg(".text$006EFA00")
int cSC4PowerSimulator_006EACF0::GetPowerPlantCount(int powerType)
{
  return powerPlantCountByType[powerType];
}
#pragma code_seg()
