typedef unsigned int uint; typedef unsigned short ushort;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
unsigned int * __fastcall FUN_00713d60(int arg1, int _edx, ushort *arg2);
unsigned int * __fastcall FUN_00713df0(int arg1, int _edx, ushort *arg2);
unsigned int * __fastcall FUN_00713e60(unsigned int *arg1);
void __fastcall FUN_00713e90(unsigned int *arg1);
unsigned short * __fastcall FUN_00713f30(unsigned short *arg1, int _edx, unsigned short *arg2);
unsigned short * __fastcall FUN_00713f90(unsigned short *arg1, int _edx, unsigned short *arg2);
int  FUN_00714000(int arg1, int arg2, int arg3);
int  FUN_00714070(int arg1, int arg2, int arg3);
void __fastcall GetOccupantCountForAllSubnetworks_007143B0(int arg1, int _edx, uint arg2, int *arg3);
ushort * __fastcall FUN_00714560(int *arg1, int _edx, ushort *arg2);
void  FUN_007145e0(int *arg1, int *arg2);
void __fastcall FUN_00714630(int arg1, int _edx, unsigned int *arg2);
void __fastcall FUN_00714660(int *arg1);
void  FUN_007146b0(int arg1, int arg2, int arg3);
int  FUN_007146f0(int arg1, int arg2, int arg3);
void __fastcall FUN_00716950(int arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4);
/* WARNING: Removing unreachable block (ram,0x007169e4) */ void __fastcall FUN_007169c0(int *arg1, int _edx, uint arg2, unsigned int arg3);
int  FUN_00716a10(int arg1, int arg2, int arg3);
void  FUN_00716a70(int *arg1, int *arg2);
unsigned int __fastcall FUN_00717c90(int arg1);
void __fastcall FUN_00717d30(int arg1, int _edx, float *arg2);
void __fastcall FUN_00717e00(int arg1, int _edx, float *arg2);
void __fastcall FUN_007183b0(int arg1);
void __fastcall FUN_007188a0(int arg1, int _edx, int *arg2);
void __fastcall FUN_00718930(int arg1);
void  FUN_007189a0(int arg1, unsigned int *arg2, unsigned int *arg3);
int __fastcall FUN_00718a80(int arg1);
double __fastcall FUN_0071cb20(int arg1, int _edx, float arg2);
unsigned int  GetSimulatorType_0071FFA0();
extern unsigned char DAT_00b207e4;
extern unsigned char DAT_00b43ccc;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43d5c;
extern unsigned char DAT_00b43dc0;
extern unsigned char DAT_00b43dd8;
extern unsigned char DAT_00b4b354;
extern unsigned char DAT_00b4b358;
extern unsigned char DAT_00b4b360;
extern unsigned char DAT_00b4b364;
extern unsigned char DAT_00b4b36c;
extern unsigned char DAT_00b4b378;

unsigned int * __fastcall FUN_00713d60(int arg1, int _edx, ushort *arg2);
unsigned int * __fastcall FUN_00713df0(int arg1, int _edx, ushort *arg2);
unsigned int * __fastcall FUN_00713e60(unsigned int *arg1);
void __fastcall FUN_00713e90(unsigned int *arg1);
unsigned short * __fastcall FUN_00713f30(unsigned short *arg1, int _edx, unsigned short *arg2);
unsigned short * __fastcall FUN_00713f90(unsigned short *arg1, int _edx, unsigned short *arg2);
int  FUN_00714000(int arg1, int arg2, int arg3);
int  FUN_00714070(int arg1, int arg2, int arg3);
void __fastcall GetOccupantCountForAllSubnetworks_007143B0(int arg1, int _edx, uint arg2, int *arg3);
ushort * __fastcall FUN_00714560(int *arg1, int _edx, ushort *arg2);
void  FUN_007145e0(int *arg1, int *arg2);
void __fastcall FUN_00714630(int arg1, int _edx, unsigned int *arg2);
void __fastcall FUN_00714660(int *arg1);
void  FUN_007146b0(int arg1, int arg2, int arg3);
int  FUN_007146f0(int arg1, int arg2, int arg3);
void __fastcall FUN_00716950(int arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4);
/* WARNING: Removing unreachable block (ram,0x007169e4) */ void __fastcall FUN_007169c0(int *arg1, int _edx, uint arg2, unsigned int arg3);
int  FUN_00716a10(int arg1, int arg2, int arg3);
void  FUN_00716a70(int *arg1, int *arg2);
unsigned int __fastcall FUN_00717c90(int arg1);
void __fastcall FUN_00717d30(int arg1, int _edx, float *arg2);
void __fastcall FUN_00717e00(int arg1, int _edx, float *arg2);
void __fastcall FUN_007183b0(int arg1);
void __fastcall FUN_007188a0(int arg1, int _edx, int *arg2);
void __fastcall FUN_00718930(int arg1);
void  FUN_007189a0(int arg1, unsigned int *arg2, unsigned int *arg3);
int __fastcall FUN_00718a80(int arg1);
double __fastcall FUN_0071cb20(int arg1, int _edx, float arg2);

#pragma code_seg(".text$0071FFA0")
unsigned int  GetSimulatorType_0071FFA0()
{
  return 0x88027f0d;
}

class cSC4TrafficSimulator_0071FFB0
{
public:
  float GetTripScale();
  float GetTripScaleForDisplay();
  float GetLastMonthlyIncome();
  float GetFreightScalingFactor();
  int GetFerryTerminalCount(int type);
  void *GetTrafficStats();
  uint GetDesiredLotInsertionPoint();

  char unknown_0x000[0x128];
  int ferryTerminalCounts[1]; // more than one; the number is not known
  char unknown_0x12c[0xb8];
  unsigned int trafficStats;
  char unknown_0x1e8[0x5a0];
  float lastMonthlyIncome;
  char unknown_0x78c[0x88];
  int unknown_0x814;
  char unknown_0x818[0xec];
  uint desiredLotInsertionPoint;
  char unknown_0x908[0x34c];
  float tripScale;
  char unknown_0xc58[0x9c];
  float freightScalingFactor;
  char unknown_0xcf8[0x4];
  float tripScaleForDisplay;
};

#pragma code_seg(".text$0071FFB0")
float cSC4TrafficSimulator_0071FFB0::GetTripScale()
{
  return tripScale;
}

#pragma code_seg(".text$0071FFC0")
float cSC4TrafficSimulator_0071FFB0::GetTripScaleForDisplay()
{
  return tripScaleForDisplay;
}

#pragma code_seg(".text$0071FFD0")
float cSC4TrafficSimulator_0071FFB0::GetLastMonthlyIncome()
{
  return lastMonthlyIncome;
}

#pragma code_seg(".text$0071FFE0")
float cSC4TrafficSimulator_0071FFB0::GetFreightScalingFactor()
{
  return freightScalingFactor;
}

#pragma code_seg(".text$0071FFF0")
int cSC4TrafficSimulator_0071FFB0::GetFerryTerminalCount(int type)
{
  return ferryTerminalCounts[type];
}

#pragma code_seg(".text$00720000")
void *cSC4TrafficSimulator_0071FFB0::GetTrafficStats()
{
  return &trafficStats;
}

#pragma code_seg(".text$00720010")
uint cSC4TrafficSimulator_0071FFB0::GetDesiredLotInsertionPoint()
{
  if (unknown_0x814 == 1) {
    return desiredLotInsertionPoint;
  }
  return 0;
}
#pragma code_seg()
