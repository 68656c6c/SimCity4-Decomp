typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
void __fastcall GetCellHQ_006F7A10(int arg1, int _edx, uint arg2, uint arg3);
void __fastcall FUN_006f7a60(int arg1, int _edx, uint arg2, uint arg3, char arg4);
void __fastcall GetCellHQByWealth_006F7AB0(int arg1, int _edx, uint arg2, uint arg3, char arg4);
unsigned int  FUN_006f7b00(int *arg1, unsigned int *arg2);
void  SetAutoBudget_006F7DA0(int *arg1, unsigned int arg2);
void  FUN_006f7dc0();
int __fastcall FUN_006f7dd0(int *arg1);
void  FUN_006f8970(int *arg1, int *arg2, code *arg3, unsigned int arg4);
void  FUN_006f9340(unsigned int arg1, int *arg2, float *arg3, float *arg4, float *arg5);
uint __fastcall EndSchoolStrike_006F9470(int *arg1);
uint __fastcall FUN_006f94b0(int *arg1);
unsigned int  FUN_006f94f0(int *arg1, int arg2, unsigned int arg3);
int __fastcall GetSchoolBuildingCount_006F9590(int arg1);
int __fastcall GetHospitalBuildingCount_006F9600(int arg1);
int  FUN_006fba70(int arg1, int arg2, int arg3);
void __fastcall FUN_006fcb40(int *arg1);
void __fastcall FUN_006fcbd0(int *arg1);
void  FUN_006fcc50(int arg1, int arg2, unsigned int arg3);
int  FUN_006fcc80(int arg1, int arg2, int arg3);
unsigned int  FUN_006fea40();
void  FUN_006fea90();
extern unsigned char DAT_00b0d440;
extern unsigned char DAT_00b207e4;
extern unsigned char DAT_00b43ca8;
extern unsigned char DAT_00b43ccc;
extern unsigned char DAT_00b43d9c;
extern unsigned char DAT_00b4af90;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00ab2be4;
extern unsigned char PTR_FUN_00ab2bfc;
extern unsigned char PTR_FUN_00ab2c10;

void __fastcall GetCellHQ_006F7A10(int arg1, int _edx, uint arg2, uint arg3);
void __fastcall FUN_006f7a60(int arg1, int _edx, uint arg2, uint arg3, char arg4);
void __fastcall GetCellHQByWealth_006F7AB0(int arg1, int _edx, uint arg2, uint arg3, char arg4);
unsigned int  FUN_006f7b00(int *arg1, unsigned int *arg2);
void  SetAutoBudget_006F7DA0(int *arg1, unsigned int arg2);
void  FUN_006f7dc0();
int __fastcall FUN_006f7dd0(int *arg1);
void  FUN_006f8970(int *arg1, int *arg2, code *arg3, unsigned int arg4);
void  FUN_006f9340(unsigned int arg1, int *arg2, float *arg3, float *arg4, float *arg5);
uint __fastcall EndSchoolStrike_006F9470(int *arg1);
uint __fastcall FUN_006f94b0(int *arg1);
unsigned int  FUN_006f94f0(int *arg1, int arg2, unsigned int arg3);
int __fastcall GetSchoolBuildingCount_006F9590(int arg1);
int __fastcall GetHospitalBuildingCount_006F9600(int arg1);
int  FUN_006fba70(int arg1, int arg2, int arg3);
void __fastcall FUN_006fcb40(int *arg1);
void __fastcall FUN_006fcbd0(int *arg1);
void  FUN_006fcc50(int arg1, int arg2, unsigned int arg3);
int  FUN_006fcc80(int arg1, int arg2, int arg3);
void  FUN_006fea90();

#pragma code_seg(".text$006FEA40")
unsigned int  FUN_006fea40()
{
  return 200;
}

class cSC4ResidentialSimulator_006FEA50
{
public:
  bool GetGlobalAutoBudgetForSchools();
  bool GetGlobalAutoBudgetForHospitals();

  char unknown_0x000[0x3c8];
  bool globalAutoBudgetForSchools;
  bool globalAutoBudgetForHospitals;
};

#pragma code_seg(".text$006FEA50")
bool cSC4ResidentialSimulator_006FEA50::GetGlobalAutoBudgetForSchools()
{
  return globalAutoBudgetForSchools;
}

#pragma code_seg(".text$006FEA70")
bool cSC4ResidentialSimulator_006FEA50::GetGlobalAutoBudgetForHospitals()
{
  return globalAutoBudgetForHospitals;
}
#pragma code_seg()
