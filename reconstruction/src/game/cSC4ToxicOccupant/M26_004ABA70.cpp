typedef unsigned int uint; typedef unsigned char byte;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
void  FUN_004a9f60(unsigned int arg1, double arg2);
void  SetProduced_004A9FC0(unsigned int arg1, double arg2);
void  SetDemanded_004AA020(unsigned int arg1, double arg2);
void  FUN_004aa080(unsigned int arg1, double arg2);
unsigned char __fastcall GetLocalDeals_004AA0C0(int arg1);
unsigned int __fastcall FUN_004aa200(int *arg1);
int * __fastcall FUN_004aa2e0(int *arg1, int _edx, int *arg2, int arg3, int *arg4);
unsigned int __fastcall GetWorldHemisphere_004ABCC0(int arg1);
bool  FUN_004ad9c0(int *arg1);
void __fastcall FUN_004ad9e0(int arg1, int _edx, int arg2);
unsigned int __fastcall FUN_004adaa0(int *arg1);
void __fastcall GetBoundingBox_004ADAE0(int arg1, int _edx, float *arg2, float *arg3);
void __fastcall FUN_004adb30(int arg1, int _edx, unsigned int *arg2);
bool __fastcall FUN_004adb50(int arg1, int _edx, int *arg2);
void __fastcall FUN_004adcf0(int arg1);
uint  FUN_004ade80(int arg1, byte arg2, byte arg3, byte arg4);
unsigned int  FUN_004adf00(int *arg1);
void __fastcall FUN_004adf50(int arg1);
unsigned char __fastcall FUN_004ae030(int *arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4);
bool  FUN_004ae090(int *arg1, unsigned int arg2, unsigned int arg3, unsigned int arg4);
unsigned int __fastcall SafeGetTileInfoAtCell_004AE0C0(int *arg1, int _edx, int arg2, int arg3);
unsigned int __fastcall FUN_004ae140(int *arg1, int _edx, unsigned int arg2, unsigned int arg3);
unsigned int __fastcall FUN_004ae160(int *arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5);
void __fastcall FUN_004ae190(int *arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4);
void __fastcall FUN_004ae1d0(int *arg1, int _edx, unsigned int arg2, unsigned int arg3, int arg4, byte arg5, byte arg6);
unsigned int __fastcall FUN_004ae350(int *arg1, int _edx, uint arg2, int *arg3);
void  FUN_004ae3e0();
extern unsigned char DAT_00b217e0;
extern unsigned char DAT_00b43cd8;
extern unsigned char DAT_00b43d1c;
extern unsigned char PTR_DAT_00b09574;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00a8faf8;
extern unsigned char PTR_FUN_00a8fb10;
extern unsigned char PTR_FUN_00a8fb20;
extern unsigned char PTR_FUN_00a8fc88;
extern unsigned char PTR_FUN_00a8fca0;
extern unsigned char PTR_FUN_00a8fd04;
extern unsigned char PTR_FUN_00a8fd20;
extern unsigned char PTR_FUN_00a8fda8;
extern unsigned char PTR_PTR_00a80784;
extern unsigned char PTR_PTR_00a81174;
extern unsigned char PTR_PTR_00a8fc6c;
extern unsigned char PTR_s_toxic_disaster_fx_00a8fc57_1_00b09580;

void  FUN_004a9f60(unsigned int arg1, double arg2);
void  SetProduced_004A9FC0(unsigned int arg1, double arg2);
void  SetDemanded_004AA020(unsigned int arg1, double arg2);
void  FUN_004aa080(unsigned int arg1, double arg2);
unsigned char __fastcall GetLocalDeals_004AA0C0(int arg1);
unsigned int __fastcall FUN_004aa200(int *arg1);
int * __fastcall FUN_004aa2e0(int *arg1, int _edx, int *arg2, int arg3, int *arg4);
unsigned int __fastcall GetWorldHemisphere_004ABCC0(int arg1);
bool  FUN_004ad9c0(int *arg1);
void __fastcall FUN_004ad9e0(int arg1, int _edx, int arg2);
unsigned int __fastcall FUN_004adaa0(int *arg1);
void __fastcall GetBoundingBox_004ADAE0(int arg1, int _edx, float *arg2, float *arg3);
bool __fastcall FUN_004adb50(int arg1, int _edx, int *arg2);
void __fastcall FUN_004adcf0(int arg1);
unsigned int  FUN_004adf00(int *arg1);
void __fastcall FUN_004adf50(int arg1);
unsigned char __fastcall FUN_004ae030(int *arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4);
bool  FUN_004ae090(int *arg1, unsigned int arg2, unsigned int arg3, unsigned int arg4);
unsigned int __fastcall SafeGetTileInfoAtCell_004AE0C0(int *arg1, int _edx, int arg2, int arg3);
unsigned int __fastcall FUN_004ae140(int *arg1, int _edx, unsigned int arg2, unsigned int arg3);
unsigned int __fastcall FUN_004ae160(int *arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5);
void __fastcall FUN_004ae190(int *arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4);
void __fastcall FUN_004ae1d0(int *arg1, int _edx, unsigned int arg2, unsigned int arg3, int arg4, byte arg5, byte arg6);
unsigned int __fastcall FUN_004ae350(int *arg1, int _edx, uint arg2, int *arg3);
void  FUN_004ae3e0();

class cSC4RegionalCity_004ABA70
{
public:
  void GetPosition(uint *x, uint *z);
  void GetCitySize(uint *x, uint *z);
  void SetCitySize(uint x, uint z);
  void GetWorldPosition(float *x, float *z);
  void SetWorldPosition(float x, float z);

  char unknown_0x000[0x14];
  uint positionX;
  uint positionZ;
  uint citySizeX;
  uint citySizeZ;
  char unknown_0x024[0x124];
  float worldPositionX;
  float worldPositionZ;
};

#pragma code_seg(".text$004ABA70")
void cSC4RegionalCity_004ABA70::GetPosition(uint *x, uint *z)
{
  *x = positionX;
  *z = positionZ;
}

#pragma code_seg(".text$004ABA90")
void cSC4RegionalCity_004ABA70::GetCitySize(uint *x, uint *z)
{
  *x = citySizeX;
  *z = citySizeZ;
}

#pragma code_seg(".text$004ABAB0")
void cSC4RegionalCity_004ABA70::SetCitySize(uint x, uint z)
{
  citySizeX = x;
  citySizeZ = z;
}

#pragma code_seg(".text$004ABC60")
void cSC4RegionalCity_004ABA70::GetWorldPosition(float *x, float *z)
{
  *x = worldPositionX;
  *z = worldPositionZ;
}

#pragma code_seg(".text$004ABC80")
void cSC4RegionalCity_004ABA70::SetWorldPosition(float x, float z)
{
  worldPositionX = x;
  worldPositionZ = z;
}

#pragma code_seg(".text$004ADB30")
void __fastcall FUN_004adb30(int arg1, int _edx, unsigned int *arg2)
{
  *arg2 = *(unsigned int *)(arg1 + 0x4c);
  arg2[1] = *(unsigned int *)(arg1 + 0x50);
  arg2[2] = *(unsigned int *)(arg1 + 0x54);
  return;
}

#pragma code_seg(".text$004ADE80")
uint  FUN_004ade80(int arg1, byte arg2, byte arg3, byte arg4)
{
  return ((arg1 << 8 | (uint)arg4) << 8 | (uint)arg2) << 8 | (uint)arg3;
}
#pragma code_seg()
