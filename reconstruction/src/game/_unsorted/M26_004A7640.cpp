typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
bool __fastcall FUN_004a6c80(int *arg1);
unsigned int __fastcall FUN_004a74e0(int *arg1, int _edx, uint arg2, int *arg3);
int *  FUN_004a7560(int *arg1, unsigned long long arg2);
double __fastcall FUN_004a7580(int arg1, int _edx, uint arg2);
void  FUN_004a7700(unsigned int *arg1, unsigned int arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5, code *arg6);
void  FUN_004a7770(int arg1, int arg2, int arg3, unsigned int arg4, unsigned int arg5, unsigned int arg6, unsigned int arg7, code *arg8);
int __fastcall FUN_004a7800(int *arg1);
void  FUN_004a7a70(int arg1, int arg2, int arg3, unsigned int arg4, unsigned int arg5, unsigned int arg6, unsigned int arg7, code *arg8);
int * __fastcall FUN_004a7b40(int arg1, int _edx, int arg2, int arg3, int arg4);
void __fastcall FUN_004a83a0(int *arg1, int _edx, int *arg2, int arg3, int arg4, int *arg5, int arg6);
int __fastcall FUN_004a8530(int *arg1, int _edx, unsigned int arg2);
unsigned int __fastcall SetLocalDeals_004A90D0(int *arg1, int _edx, unsigned int arg2);
unsigned int __fastcall UpdateLocalDeals_004A9110(int arg1);
void __fastcall FUN_004a9890(int arg1);
void __fastcall FUN_004a9970(int arg1);
void  FUN_004a9c00(int arg1);
void __fastcall FUN_004a9c50(int *arg1, int _edx, int *arg2, int arg3, int arg4, int *arg5, int arg6);
extern unsigned char DAT_00b207dc;
extern unsigned char DAT_00b20d58;
extern unsigned char DAT_00b217b8;
extern unsigned char DAT_00b43c94;
extern unsigned char PTR_DAT_00b09554;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_s_Regional_Settings_00b09550;
extern unsigned char PTR_s_Terrain_type_00b09558;
extern unsigned char PTR_s_Water_Max_00b09560;
extern unsigned char PTR_s_Water_Min_00b0955c;
extern unsigned char PTR_s_region_ini_00b0954c;

bool __fastcall FUN_004a6c80(int *arg1);
unsigned int __fastcall FUN_004a74e0(int *arg1, int _edx, uint arg2, int *arg3);
int *  FUN_004a7560(int *arg1, unsigned long long arg2);
double __fastcall FUN_004a7580(int arg1, int _edx, uint arg2);
void  FUN_004a7700(unsigned int *arg1, unsigned int arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5, code *arg6);
void  FUN_004a7770(int arg1, int arg2, int arg3, unsigned int arg4, unsigned int arg5, unsigned int arg6, unsigned int arg7, code *arg8);
int __fastcall FUN_004a7800(int *arg1);
void  FUN_004a7a70(int arg1, int arg2, int arg3, unsigned int arg4, unsigned int arg5, unsigned int arg6, unsigned int arg7, code *arg8);
int * __fastcall FUN_004a7b40(int arg1, int _edx, int arg2, int arg3, int arg4);
void __fastcall FUN_004a83a0(int *arg1, int _edx, int *arg2, int arg3, int arg4, int *arg5, int arg6);
int __fastcall FUN_004a8530(int *arg1, int _edx, unsigned int arg2);
unsigned int __fastcall SetLocalDeals_004A90D0(int *arg1, int _edx, unsigned int arg2);
unsigned int __fastcall UpdateLocalDeals_004A9110(int arg1);
void __fastcall FUN_004a9890(int arg1);
void __fastcall FUN_004a9970(int arg1);
void  FUN_004a9c00(int arg1);
void __fastcall FUN_004a9c50(int *arg1, int _edx, int *arg2, int arg3, int arg4, int *arg5, int arg6);

extern "C" char *strcpy(char *target, const char *source);

class cSC4RegionalCity_004A7640
{
public:
  virtual int vfn_0x00();
  virtual int vfn_0x04();
  virtual int vfn_0x08();
  virtual int vfn_0x0c();
  virtual int vfn_0x10();
  virtual int vfn_0x14();
  virtual int vfn_0x18();
  virtual int vfn_0x1c();
  virtual int vfn_0x20();
  virtual int vfn_0x24();
  virtual int vfn_0x28();
  virtual int vfn_0x2c();
  virtual int vfn_0x30();
  virtual int vfn_0x34();
  virtual int vfn_0x38();
  virtual int vfn_0x3c();
  virtual int vfn_0x40();
  virtual int vfn_0x44();
  virtual int vfn_0x48();
  virtual int vfn_0x4c();
  virtual int vfn_0x50();
  virtual int vfn_0x54();
  virtual int vfn_0x58();
  virtual int vfn_0x5c();
  virtual int vfn_0x60();
  virtual int vfn_0x64();
  virtual int vfn_0x68();
  virtual int vfn_0x6c();
  virtual int vfn_0x70();
  virtual int vfn_0x74();
  virtual int vfn_0x78();
  virtual int vfn_0x7c();
  virtual int vfn_0x80();
  virtual int vfn_0x84();
  virtual int vfn_0x88();
  virtual int vfn_0x8c();
  virtual int vfn_0x90();
  virtual int vfn_0x94();
  virtual int vfn_0x98();
  virtual int vfn_0x9c();
  virtual int vfn_0xa0();
  virtual int vfn_0xa4();
  virtual int vfn_0xa8();
  virtual int vfn_0xac();
  virtual int vfn_0xb0();
  virtual int vfn_0xb4();
  virtual int vfn_0xb8();
  virtual int vfn_0xbc();
  virtual int vfn_0xc0();
  virtual int vfn_0xc4();
  virtual int vfn_0xc8();
  virtual int vfn_0xcc();
  virtual int vfn_0xd0();
  virtual int vfn_0xd4();
  virtual int vfn_0xd8();
  virtual int vfn_0xdc();
  virtual int vfn_0xe0();
  virtual int vfn_0xe4();
  virtual int vfn_0xe8();
  virtual int vfn_0xec();
  virtual int vfn_0xf0();
  virtual int vfn_0xf4();
  virtual int vfn_0xf8();
  virtual int vfn_0xfc();
  virtual int vfn_0x100();
  virtual int vfn_0x104();
  virtual int vfn_0x108();
  double GetBudget();
  double GetIncome();
  virtual bool IsTutorial();
  void SetupPreferences(char *preferences);

  char unknown_0x008[0x30];
  unsigned int unknown_0x038;
  char unknown_0x03c[0x98];
  const char *unknown_0x0d4;
  char unknown_0x0d8[0x24];
  const char *unknown_0x0fc;
  char unknown_0x100[0x70];
  double budget;
  double income;
};

#pragma code_seg(".text$004A7640")
double cSC4RegionalCity_004A7640::GetBudget()
{
  return budget;
}

#pragma code_seg(".text$004A7660")
double cSC4RegionalCity_004A7640::GetIncome()
{
  return income;
}

#pragma code_seg(".text$004A76E0")
bool cSC4RegionalCity_004A7640::IsTutorial()
{
  return vfn_0x104() != -1;
}

#pragma code_seg(".text$004A78A0")
void cSC4RegionalCity_004A7640::SetupPreferences(char *preferences)
{
  strcpy(preferences, unknown_0x0d4);
  strcpy(preferences + 0x200, unknown_0x0fc);
  *(unsigned int *)(preferences + 0x400) = unknown_0x038;
}
#pragma code_seg()
