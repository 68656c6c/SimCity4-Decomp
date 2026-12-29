typedef unsigned int uint; typedef unsigned char byte; typedef unsigned short ushort;
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined4; typedef unsigned long long undefined8; typedef unsigned long long ulonglong; typedef long long longlong;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...); typedef double float10;
int GetGarbageScalingFactor_006E3190(...);
void __fastcall FUN_006e31c0(int *arg1, int _edx, undefined4 arg2, undefined4 arg3);
int GarbagePutInLandfill_006E3250(...);
void __fastcall AddToGarbageSupply_006E32E0(int arg1, int _edx, int arg2);
undefined4 __fastcall Write_006E3380(int arg1, int _edx, int *arg2);
void __fastcall GetRecyclingCenterCurrentCapacity_006E3720(int *arg1);
int __fastcall GetRequestedShare_006E3BC0(int arg1, int _edx, int *arg2);
void  FUN_006e3c80(int *arg1, undefined4 arg2, undefined4 arg3);
int FUN_006e3d00(...);
void __fastcall FUN_006e3f50(int arg1);
void __fastcall FUN_006e3fe0(int *arg1, int _edx, int *arg2, undefined4 arg3, undefined4 arg4, uint arg5, uint *arg6, uint arg7);
int FUN_006e41f0(...);
int FUN_006e4270(...);
void __fastcall FUN_006e44b0(int arg1);
int FUN_006e45f0(...);
int GetGarbageBuildings_006E4C70(...);
int FUN_006e4e20(...);
undefined4  GetLandfillTileCapacity_006E4F10();
undefined4  GetRequesterSatisfactionId_006E5030();
undefined4  GetMaxAirPollutionLevelForUI_006E5060();
undefined4  GetMaxWaterPollutionLevelForUI_006E5070();
undefined4  GetMaxGarbagePollutionLevelForUI_006E5080();
undefined4  GetMaxRadiationPollutionLevelForUI_006E5090();
void  FUN_006e50a0();
void  FUN_006e50b0();
void  FUN_006e50c0();
int FUN_006e5150(...);
int FUN_006e5660(...);
int FUN_006e56e0(...);
undefined4  FUN_006e59d0();
int FUN_00411870(...);
int FUN_00413dd0(...);
int FUN_00413f70(...);
int FUN_00413fe0(...);
int FUN_005d99a0(...);
int FUN_005dab70(...);
int FUN_005daff0(...);
int FUN_005e55e0(...);
int FUN_005e5620(...);
int FUN_005f4250(...);
int FUN_005f4700(...);
int FUN_005fd450(...);
int FUN_005fd480(...);
int FUN_005fd4f0(...);
int FUN_005fe4f0(...);
int QueryInterface_006E2CD0(...);
int FUN_007d0410(...);
int FUN_008793ec(...);
int FUN_0090cf63(...);
extern undefined DAT_00b207e4;
extern undefined DAT_00b43c94;
extern undefined DAT_00b43cec;
extern undefined DAT_00b43d08;
extern undefined DAT_00b49b90;
extern undefined DAT_00b49b94;
extern undefined DAT_00b49b98;
extern undefined DAT_00b49b9c;
extern undefined DAT_00b49ba0;
extern undefined DAT_00b49ba4;
extern undefined DAT_00b49ba8;
extern undefined DAT_00b49bac;
extern undefined DAT_00b49bb0;
extern undefined DAT_00b49bb4;
extern undefined DAT_00b49bb8;
extern undefined DAT_00b49bbc;
extern undefined DAT_00b49bc0;
extern undefined DAT_00b49bc4;
extern undefined PTR_FUN_00ab25e8;
extern undefined PTR_FUN_00ab2600;
extern undefined PTR_FUN_00ab261c;
extern undefined PTR_FUN_00ab2630;
extern undefined PTR_PTR_00a80784;
extern undefined PTR_PTR_00a81174;
extern undefined PTR_PTR_00ab0d68;

void __fastcall FUN_006e31c0(int *arg1, int _edx, undefined4 arg2, undefined4 arg3);
void __fastcall AddToGarbageSupply_006E32E0(int arg1, int _edx, int arg2);
undefined4 __fastcall Write_006E3380(int arg1, int _edx, int *arg2);
void __fastcall GetRecyclingCenterCurrentCapacity_006E3720(int *arg1);
int __fastcall GetRequestedShare_006E3BC0(int arg1, int _edx, int *arg2);
void  FUN_006e3c80(int *arg1, undefined4 arg2, undefined4 arg3);
void __fastcall FUN_006e3f50(int arg1);
void __fastcall FUN_006e3fe0(int *arg1, int _edx, int *arg2, undefined4 arg3, undefined4 arg4, uint arg5, uint *arg6, uint arg7);
void __fastcall FUN_006e44b0(int arg1);
undefined4  GetLandfillTileCapacity_006E4F10();
undefined4  GetMaxAirPollutionLevelForUI_006E5060();
undefined4  GetMaxWaterPollutionLevelForUI_006E5070();
undefined4  GetMaxGarbagePollutionLevelForUI_006E5080();
undefined4  GetMaxRadiationPollutionLevelForUI_006E5090();
void  FUN_006e50a0();
void  FUN_006e50b0();
void  FUN_006e50c0();
undefined4  FUN_006e59d0();

struct FacilityNode
{
  FacilityNode *next;
  FacilityNode *previous;
};

class cSC4PollutionSimulator_006E3340
{
public:
  int GetGarbageSupply();
  void *GetPollutionGrid(int type);
  void GetWorstAirTract(uint *x, uint *z, uint *value);
  void GetWorstWaterTract(uint *x, uint *z, uint *value);
  void GetWorstGarbageTract(uint *x, uint *z, uint *value);
  uint GetGarbageCapacity();
  int GetIncineratorCount();
  int GetWasteToEnergyBuildingCount();
  int GetRecyclingCenterCount();
  int GetWaterTreatmentPlantCount();

  char unknown_0x000[0x4c];
  void *unknown_0x04c;
  void *pollutionGrids[3];
  char unknown_0x05c[0xc];
  FacilityNode *waterTreatmentPlants;
  FacilityNode *incinerators;
  FacilityNode *wasteToEnergyBuildings;
  FacilityNode *recyclingCenters;
  char unknown_0x078[0x198];
  ushort worstAirTractX;
  ushort worstAirTractZ;
  uint worstAirValue;
  ushort worstWaterTractX;
  ushort worstWaterTractZ;
  uint worstWaterValue;
  ushort worstGarbageTractX;
  ushort worstGarbageTractZ;
  uint worstGarbageValue;
  char unknown_0x228[0x4];
  int garbageSupply;
  uint garbageCapacity;
};

#pragma code_seg(".text$006E3340")
int cSC4PollutionSimulator_006E3340::GetGarbageSupply()
{
  if (garbageSupply < 0) {
    garbageSupply = 0;
  }
  return garbageSupply;
}

#pragma code_seg(".text$006E3360")
void *cSC4PollutionSimulator_006E3340::GetPollutionGrid(int type)
{
  if (type == 3) {
    return unknown_0x04c;
  }
  return pollutionGrids[type];
}

#pragma code_seg(".text$006E4FA0")
void cSC4PollutionSimulator_006E3340::GetWorstAirTract(uint *x, uint *z, uint *value)
{
  *x = worstAirTractX;
  *z = worstAirTractZ;
  *value = worstAirValue;
}

#pragma code_seg(".text$006E4FD0")
void cSC4PollutionSimulator_006E3340::GetWorstWaterTract(uint *x, uint *z, uint *value)
{
  *x = worstWaterTractX;
  *z = worstWaterTractZ;
  *value = worstWaterValue;
}

#pragma code_seg(".text$006E5000")
void cSC4PollutionSimulator_006E3340::GetWorstGarbageTract(uint *x, uint *z, uint *value)
{
  *x = worstGarbageTractX;
  *z = worstGarbageTractZ;
  *value = worstGarbageValue;
}

#pragma code_seg(".text$006E5030")
undefined4  GetRequesterSatisfactionId_006E5030()
{
  return 0xe9a4300b;
}

#pragma code_seg(".text$006E5040")
uint cSC4PollutionSimulator_006E3340::GetGarbageCapacity()
{
  return garbageCapacity;
}

#pragma code_seg(".text$006E50D0")
int cSC4PollutionSimulator_006E3340::GetIncineratorCount()
{
  int count = 0;
  for (FacilityNode *node = incinerators->next; node != incinerators; node = node->next) {
    count = count + 1;
  }
  return count;
}

#pragma code_seg(".text$006E50F0")
int cSC4PollutionSimulator_006E3340::GetWasteToEnergyBuildingCount()
{
  int count = 0;
  for (FacilityNode *node = wasteToEnergyBuildings->next; node != wasteToEnergyBuildings; node = node->next) {
    count = count + 1;
  }
  return count;
}

#pragma code_seg(".text$006E5110")
int cSC4PollutionSimulator_006E3340::GetRecyclingCenterCount()
{
  int count = 0;
  for (FacilityNode *node = recyclingCenters->next; node != recyclingCenters; node = node->next) {
    count = count + 1;
  }
  return count;
}

#pragma code_seg(".text$006E5130")
int cSC4PollutionSimulator_006E3340::GetWaterTreatmentPlantCount()
{
  int count = 0;
  for (FacilityNode *node = waterTreatmentPlants->next; node != waterTreatmentPlants; node = node->next) {
    count = count + 1;
  }
  return count;
}
#pragma code_seg()
