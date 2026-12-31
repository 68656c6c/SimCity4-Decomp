typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
void  AddLotProp_004A2670(unsigned int arg1, unsigned int arg2, unsigned int arg3);
void __fastcall FUN_004a2690(int arg1, int _edx, int *arg2);
void  FUN_004a28a0(int *arg1);
uint * __fastcall FUN_004a2930(int arg1, int _edx, uint *arg2);
uint * __fastcall FUN_004a29b0(int arg1, int _edx, uint *arg2);
/* WARNING: Removing unreachable block (ram,0x004a2c07) */ void  FUN_004a2bf0(unsigned int *arg1);
/* WARNING: Removing unreachable block (ram,0x004a2cc7) */ void  FUN_004a2cb0(unsigned int *arg1);
unsigned int  FUN_004a2d70(uint arg1, unsigned int *arg2);
bool  IsPropTypeValid_004A2DD0(uint arg1);
/* WARNING: Removing unreachable block (ram,0x004a2f2f) */ int  GetPropTypesByFamily_004A2E90(int *arg1, uint arg2);
unsigned int  IsPropInFamily_004A2F80(uint arg1, uint arg2);
unsigned int *  GetPropProfilePtr_004A2FF0(uint arg1);
int __fastcall FUN_004a3ce0(int arg1);
void  FUN_004a4530(int arg1, int arg2, int arg3);
int __fastcall FUN_004a4570(int *arg1);
void __fastcall FUN_004a45a0(int arg1, int _edx, int *arg2);
void __fastcall FUN_004a46a0(int arg1, int _edx, uint *arg2);
void __fastcall FUN_004a46f0(int *arg1, int _edx, uint arg2);
int __fastcall FUN_004a4760(int arg1, int _edx, uint *arg2);
void __fastcall GetCityLocations_004A4C20(int arg1);
void __fastcall FUN_004a5640(int arg1, int _edx, int *arg2);
extern unsigned char DAT_00a829b0;
extern unsigned char DAT_00b207e0;
extern unsigned char DAT_00b21764;
extern unsigned char DAT_00b21768;
extern unsigned char DAT_00b21778;
extern unsigned char DAT_00b2177c;
extern unsigned char DAT_00b217a0;
extern unsigned char DAT_00b217a4;
extern unsigned char DAT_00b43c94;
extern unsigned char DAT_00b43ca8;
extern unsigned char PTR_DAT_00b09568;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00a82a20;
extern unsigned char PTR_FUN_00a8f900;
extern unsigned char PTR_FUN_00a8f918;
extern unsigned char PTR_FUN_00a8f928;
extern unsigned char PTR_FUN_00a8fa40;
extern unsigned char PTR_PTR_00a80784;
extern unsigned char PTR_PTR_00a81174;
extern unsigned char PTR_s_config_bmp_00b09564;
extern unsigned char PTR_s_region_ini_00b0954c;

void  AddLotProp_004A2670(unsigned int arg1, unsigned int arg2, unsigned int arg3);
void __fastcall FUN_004a2690(int arg1, int _edx, int *arg2);
void  FUN_004a28a0(int *arg1);
uint * __fastcall FUN_004a2930(int arg1, int _edx, uint *arg2);
uint * __fastcall FUN_004a29b0(int arg1, int _edx, uint *arg2);
/* WARNING: Removing unreachable block (ram,0x004a2c07) */ void  FUN_004a2bf0(unsigned int *arg1);
/* WARNING: Removing unreachable block (ram,0x004a2cc7) */ void  FUN_004a2cb0(unsigned int *arg1);
unsigned int  FUN_004a2d70(uint arg1, unsigned int *arg2);
bool  IsPropTypeValid_004A2DD0(uint arg1);
/* WARNING: Removing unreachable block (ram,0x004a2f2f) */ int  GetPropTypesByFamily_004A2E90(int *arg1, uint arg2);
unsigned int  IsPropInFamily_004A2F80(uint arg1, uint arg2);
unsigned int *  GetPropProfilePtr_004A2FF0(uint arg1);
int __fastcall FUN_004a3ce0(int arg1);
int __fastcall FUN_004a4570(int *arg1);
void __fastcall FUN_004a45a0(int arg1, int _edx, int *arg2);
void __fastcall FUN_004a46a0(int arg1, int _edx, uint *arg2);
void __fastcall FUN_004a46f0(int *arg1, int _edx, uint arg2);
int __fastcall FUN_004a4760(int arg1, int _edx, uint *arg2);
void __fastcall GetCityLocations_004A4C20(int arg1);
void __fastcall FUN_004a5640(int arg1, int _edx, int *arg2);

#pragma code_seg(".text$004A4530")
void  FUN_004a4530(int arg1, int arg2, int arg3)
{
  unsigned int u1;
  
  if (arg1 != arg3) {
    **(int **)(arg3 + 4) = arg1;
    **(int **)(arg2 + 4) = arg3;
    **(int **)(arg1 + 4) = arg2;
    u1 = *(unsigned int *)(arg1 + 4);
    *(unsigned int *)(arg1 + 4) = *(unsigned int *)(arg3 + 4);
    *(unsigned int *)(arg3 + 4) = *(unsigned int *)(arg2 + 4);
    *(unsigned int *)(arg2 + 4) = u1;
  }
  return;
}

class cSC4Region_004A4CC0
{
public:
  void GetWaterPrefs(unsigned char *first, unsigned char *second);

  char unknown_0x00[0x38];
  unsigned char unknown_0x38;
  char unknown_0x39[0x3];
  unsigned char unknown_0x3c;
};

#pragma code_seg(".text$004A4CC0")
void cSC4Region_004A4CC0::GetWaterPrefs(unsigned char *first, unsigned char *second)
{
  *first = unknown_0x38;
  *second = unknown_0x3c;
}
#pragma code_seg()
