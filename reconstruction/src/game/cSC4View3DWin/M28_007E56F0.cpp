typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
void  FUN_007e4730(int *arg1, int arg2);
void  FUN_007e4910(int *arg1, int arg2);
void __fastcall FUN_007e49d0(int *arg1, int _edx, uint arg2, unsigned int arg3);
int  FUN_007e4c10(int arg1, int arg2, unsigned int arg3);
void __fastcall FUN_007e4c40(uint *arg1, int _edx, uint arg2, unsigned int arg3, unsigned int arg4, uint arg5, char arg6);
int __fastcall FUN_007e4d70(int arg1, int _edx, int arg2, int arg3);
void  FUN_007e4f50();
void  FUN_007e4f90();
void  FUN_007e4fa0();
void  FUN_007e4fc0();
void  FUN_007e4fe0();
void  FUN_007e5010();
void  FUN_007e5020();
void __fastcall FUN_007e5580(int arg1);
unsigned int __fastcall QueryInterface_007E5630(int *arg1, int _edx, uint arg2, int *arg3);
void  FUN_007e56d0();
void  FUN_007e56e0();
unsigned int __fastcall FUN_007e56f0(int arg1);
void __fastcall SetKeyAccelerator_007E5700(int arg1, int _edx, int *arg2);
void __fastcall ScrollStop_007E5740(int arg1);
bool __fastcall FUN_007e5780(int arg1);
bool __fastcall CanZoomOut_007E57A0(int arg1);
void __fastcall SetCurrentViewLevel_007E5800(int *arg1, int _edx, int arg2);
void __fastcall RemoveAllViewInputControls_007E5820(int *arg1, int _edx, unsigned int arg2);
uint __fastcall PickTerrain_007E5840(int arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int *arg4, unsigned int arg5);
void __fastcall FUN_007e5910(int *arg1, int _edx, unsigned int arg2, unsigned int arg3);
bool __fastcall FUN_007e5960(int arg1, int _edx, int arg2, int arg3);
void __fastcall FUN_007e5b00(int *arg1);
void __fastcall FUN_007e5b40(int arg1);
void __fastcall FUN_007e5b70(int arg1);
void __fastcall FUN_007e5bb0(int arg1, int _edx, unsigned int arg2);
void __fastcall CloseSecondaryMenu_007E5D20(int *arg1);
void __fastcall CloseTertiaryMenu_007E5E90(int *arg1);
unsigned char __fastcall ToggleContourDisplay_007E5FB0(int arg1);
int * __fastcall FUN_007e60b0(int arg1);
char __fastcall FUN_007e60e0(int arg1, int _edx, int arg2);
unsigned int __fastcall SetZoomLimits_007E6150(int *arg1, int _edx, int arg2, int arg3);
char __fastcall SetRotation_007E61D0(int arg1, int _edx, unsigned int arg2);
char __fastcall RotateLeft_007E6220(int arg1);
char __fastcall RotateRight_007E6270(int arg1);
char __fastcall FUN_007e62c0(int arg1);
char __fastcall FUN_007e6320(int arg1);
char __fastcall SetZoomAndRotation_007E6380(int arg1, int _edx, int arg2, unsigned int arg3);
unsigned int __fastcall GetCurrentViewInputControl_007E65E0(int arg1);
extern unsigned char DAT_00abbff4;
extern unsigned char DAT_00abbffc;
extern unsigned char DAT_00b43c94;
extern unsigned char DAT_00b43cf4;
extern unsigned char DAT_00b4e428;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00abbfac;
extern unsigned char PTR_FUN_00abbfe0;
extern unsigned char PTR_FUN_00abbfec;
extern unsigned char PTR_PTR_00a80700;
extern unsigned char PTR_PTR_00a9f7d0;
extern unsigned char PTR_PTR_00a9f7dc;
extern unsigned char PTR_s_userName_00abbd38;

void  FUN_007e4730(int *arg1, int arg2);
void  FUN_007e4910(int *arg1, int arg2);
void __fastcall FUN_007e49d0(int *arg1, int _edx, uint arg2, unsigned int arg3);
int  FUN_007e4c10(int arg1, int arg2, unsigned int arg3);
void __fastcall FUN_007e4c40(uint *arg1, int _edx, uint arg2, unsigned int arg3, unsigned int arg4, uint arg5, char arg6);
int __fastcall FUN_007e4d70(int arg1, int _edx, int arg2, int arg3);
void  FUN_007e4f50();
void  FUN_007e4f90();
void  FUN_007e4fa0();
void  FUN_007e4fc0();
void  FUN_007e4fe0();
void  FUN_007e5010();
void  FUN_007e5020();
void __fastcall FUN_007e5580(int arg1);
unsigned int __fastcall QueryInterface_007E5630(int *arg1, int _edx, uint arg2, int *arg3);
void  FUN_007e56d0();
void  FUN_007e56e0();
void __fastcall SetKeyAccelerator_007E5700(int arg1, int _edx, int *arg2);
void __fastcall ScrollStop_007E5740(int arg1);
bool __fastcall FUN_007e5780(int arg1);
bool __fastcall CanZoomOut_007E57A0(int arg1);
void __fastcall SetCurrentViewLevel_007E5800(int *arg1, int _edx, int arg2);
void __fastcall RemoveAllViewInputControls_007E5820(int *arg1, int _edx, unsigned int arg2);
uint __fastcall PickTerrain_007E5840(int arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int *arg4, unsigned int arg5);
void __fastcall FUN_007e5910(int *arg1, int _edx, unsigned int arg2, unsigned int arg3);
bool __fastcall FUN_007e5960(int arg1, int _edx, int arg2, int arg3);
void __fastcall FUN_007e5b00(int *arg1);
void __fastcall FUN_007e5b40(int arg1);
void __fastcall FUN_007e5b70(int arg1);
void __fastcall FUN_007e5bb0(int arg1, int _edx, unsigned int arg2);
void __fastcall CloseSecondaryMenu_007E5D20(int *arg1);
void __fastcall CloseTertiaryMenu_007E5E90(int *arg1);
unsigned char __fastcall ToggleContourDisplay_007E5FB0(int arg1);
int * __fastcall FUN_007e60b0(int arg1);
char __fastcall FUN_007e60e0(int arg1, int _edx, int arg2);
unsigned int __fastcall SetZoomLimits_007E6150(int *arg1, int _edx, int arg2, int arg3);
char __fastcall SetRotation_007E61D0(int arg1, int _edx, unsigned int arg2);
char __fastcall RotateLeft_007E6220(int arg1);
char __fastcall RotateRight_007E6270(int arg1);
char __fastcall FUN_007e62c0(int arg1);
char __fastcall FUN_007e6320(int arg1);
char __fastcall SetZoomAndRotation_007E6380(int arg1, int _edx, int arg2, unsigned int arg3);
unsigned int __fastcall GetCurrentViewInputControl_007E65E0(int arg1);

#pragma code_seg(".text$007E56F0")
unsigned int __fastcall FUN_007e56f0(int arg1)
{
  return *(unsigned int *)(arg1 + 0x120);
}

class cSC4View3DWin_007E57E0
{
public:
  void GetCurrentViewLevelInfo(uint *info);
  uint GetCurrentViewLevel();
  bool GetTerrainQueryEnabled();

  char unknown_0x000[0x126];
  bool terrainQueryEnabled;
  char unknown_0x127[0x1fd];
  uint currentViewLevel;
};

#pragma code_seg(".text$007E57E0")
void cSC4View3DWin_007E57E0::GetCurrentViewLevelInfo(uint *info)
{
  *info = currentViewLevel;
}

#pragma code_seg(".text$007E57F0")
uint cSC4View3DWin_007E57E0::GetCurrentViewLevel()
{
  return currentViewLevel;
}

#pragma code_seg(".text$007E5900")
bool cSC4View3DWin_007E57E0::GetTerrainQueryEnabled()
{
  return terrainQueryEnabled;
}
#pragma code_seg()
