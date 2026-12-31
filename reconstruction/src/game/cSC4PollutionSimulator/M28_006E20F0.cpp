typedef unsigned int uint; typedef unsigned char byte;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
void  FUN_006e17e0();
void  FUN_006e17f0();
void  FUN_006e1800();
void  FUN_006e1810();
void  FUN_006e1820();
unsigned int __fastcall FUN_006e20f0(unsigned int arg1, int _edx, byte arg2);
void  FUN_006e2610(int *arg1, int arg2);
unsigned int  FUN_006e2cc0();
unsigned int __fastcall QueryInterface_006E2CD0(int *arg1, int _edx, uint arg2, int *arg3);
void  GetRecyclingCenterMaxCapacity_006E2D70(int *arg1, unsigned int *arg2);
void  FUN_006e2da0(unsigned int arg1, int *arg2, unsigned int *arg3);
void __fastcall GetIncineratorCurrentCapacity_006E2DD0(int *arg1, int _edx, unsigned int arg2, unsigned int *arg3);
void __fastcall GetWasteToEnergyCurrentCapacity_006E2DF0(int *arg1, int _edx, unsigned int arg2, unsigned int *arg3);
void __fastcall GetWaterTreatmentMaxCapacity_006E2E10(int *arg1, int _edx, unsigned int arg2, unsigned int *arg3);
void __fastcall GetWaterTreatmentCurrentCapacity_006E2E30(int *arg1, int _edx, unsigned int arg2, unsigned int *arg3);
void __fastcall GetWaterTreatmentUsedCapacity_006E2E50(int *arg1, int _edx, unsigned int arg2, unsigned int *arg3);
void  GetIncineratorUsedCapacity_006E2E70(int *arg1, unsigned int *arg2);
void  GetWasteToEnergyUsedCapacity_006E2EA0(int *arg1, unsigned int *arg2);
bool __fastcall IsRadioactive_006E2ED0(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void __fastcall GetAirValue_006E2EF0(int arg1, int _edx, int *arg2, unsigned int arg3);
void __fastcall FUN_006e2f10(int arg1, int _edx, int *arg2, unsigned int arg3);
void __fastcall GetGarbageValue_006E2F30(int arg1, int _edx, uint *arg2, unsigned int arg3);
unsigned int __fastcall FUN_006e3000(int arg1);
void __fastcall SetIsRadioactive_006E3030(int arg1, int _edx, uint arg2, uint arg3, unsigned char arg4);
void __fastcall SetAirValue_006E3070(int arg1, int _edx, uint arg2, uint arg3, unsigned int arg4);
void __fastcall FUN_006e30b0(int arg1, int _edx, uint arg2, uint arg3, unsigned int arg4);
void __fastcall SetGarbageValue_006E30F0(int arg1, int _edx, uint arg2, uint arg3);
uint  GetBuildingGarbageCapacity_006E3160(int *arg1);
void __fastcall FUN_006e31c0(int *arg1, int _edx, unsigned int arg2, unsigned int arg3);
int FUN_006e16e0(...);
extern unsigned char DAT_00b0d3fc;
extern unsigned char DAT_00b207e4;
extern unsigned char DAT_00b43c94;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43d70;
extern unsigned char DAT_00b43dc0;
extern unsigned char DAT_00b49b60;
extern unsigned char DAT_00b49b64;
extern unsigned char DAT_00b49bc4;
extern unsigned char PTR_FUN_00ab23fc;
extern unsigned char PTR_FUN_00ab2414;
extern unsigned char PTR_FUN_00ab2448;
extern unsigned char PTR_FUN_00ab2490;
extern unsigned char PTR_PTR_00ab2348;
extern unsigned char PTR_s_striking_police_00ab2326_2_00b0d3f8;

void  FUN_006e17e0();
void  FUN_006e17f0();
void  FUN_006e1800();
void  FUN_006e1810();
void  FUN_006e1820();
void  FUN_006e2610(int *arg1, int arg2);
unsigned int __fastcall QueryInterface_006E2CD0(int *arg1, int _edx, uint arg2, int *arg3);
void  GetRecyclingCenterMaxCapacity_006E2D70(int *arg1, unsigned int *arg2);
void  FUN_006e2da0(unsigned int arg1, int *arg2, unsigned int *arg3);
void __fastcall GetIncineratorCurrentCapacity_006E2DD0(int *arg1, int _edx, unsigned int arg2, unsigned int *arg3);
void __fastcall GetWasteToEnergyCurrentCapacity_006E2DF0(int *arg1, int _edx, unsigned int arg2, unsigned int *arg3);
void __fastcall GetWaterTreatmentMaxCapacity_006E2E10(int *arg1, int _edx, unsigned int arg2, unsigned int *arg3);
void __fastcall GetWaterTreatmentCurrentCapacity_006E2E30(int *arg1, int _edx, unsigned int arg2, unsigned int *arg3);
void __fastcall GetWaterTreatmentUsedCapacity_006E2E50(int *arg1, int _edx, unsigned int arg2, unsigned int *arg3);
void  GetIncineratorUsedCapacity_006E2E70(int *arg1, unsigned int *arg2);
void  GetWasteToEnergyUsedCapacity_006E2EA0(int *arg1, unsigned int *arg2);
bool __fastcall IsRadioactive_006E2ED0(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void __fastcall GetAirValue_006E2EF0(int arg1, int _edx, int *arg2, unsigned int arg3);
void __fastcall FUN_006e2f10(int arg1, int _edx, int *arg2, unsigned int arg3);
void __fastcall GetGarbageValue_006E2F30(int arg1, int _edx, uint *arg2, unsigned int arg3);
void __fastcall SetIsRadioactive_006E3030(int arg1, int _edx, uint arg2, uint arg3, unsigned char arg4);
void __fastcall SetAirValue_006E3070(int arg1, int _edx, uint arg2, uint arg3, unsigned int arg4);
void __fastcall FUN_006e30b0(int arg1, int _edx, uint arg2, uint arg3, unsigned int arg4);
void __fastcall SetGarbageValue_006E30F0(int arg1, int _edx, uint arg2, uint arg3);
uint  GetBuildingGarbageCapacity_006E3160(int *arg1);
void __fastcall FUN_006e31c0(int *arg1, int _edx, unsigned int arg2, unsigned int arg3);

#pragma code_seg(".text$006E20F0")
unsigned int __fastcall FUN_006e20f0(unsigned int arg1, int _edx, byte arg2)
{
  FUN_006e16e0();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}

#pragma code_seg(".text$006E2CC0")
unsigned int  FUN_006e2cc0()
{
  return 0x8990c065;
}

#pragma code_seg(".text$006E3000")
unsigned int __fastcall FUN_006e3000(int arg1)
{
  return *(unsigned int *)(arg1 + 0x13c);
}

class cSC4PollutionSimulator_006E3010
{
public:
  uint GetAverageWaterValue();
  void *GetRecyclingCenterEffect();

  char unknown_0x000[0x104];
  uint averageWaterValue;
  char unknown_0x108[0x2c];
  unsigned int recyclingCenterEffect;
};

#pragma code_seg(".text$006E3010")
uint cSC4PollutionSimulator_006E3010::GetAverageWaterValue()
{
  return averageWaterValue;
}

#pragma code_seg(".text$006E3150")
void *cSC4PollutionSimulator_006E3010::GetRecyclingCenterEffect()
{
  return &recyclingCenterEffect;
}
#pragma code_seg()
