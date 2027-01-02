#include "SC4MessageIDs.h"
typedef unsigned int uint; typedef unsigned char byte; typedef unsigned short ushort;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
void __fastcall FlipInternalTriangulation_00741180(int arg1, int _edx, uint arg2, uint arg3, char arg4);
void __fastcall FlipExternalTriangulation_007411F0(int arg1, int _edx, uint arg2, uint arg3, char arg4);
double __fastcall FUN_007413c0(int arg1, int _edx, uint arg2);
double __fastcall FUN_007413e0(int arg1, int _edx, uint arg2, uint arg3);
double __fastcall FUN_007414a0(int arg1, int _edx, uint *arg2);
void __fastcall GetCellCornerAltitudes_007415F0(int arg1, int _edx, uint arg2, uint arg3, unsigned int *arg4);
void __fastcall FUN_00741660(int arg1, int _edx, unsigned int *arg2);
int __fastcall FUN_00741680(int arg1, int _edx, uint arg2);
byte __fastcall FUN_00741710(int arg1, int _edx, uint arg2, uint arg3);
unsigned char __fastcall FUN_00741740(int arg1);
unsigned char  GetPlumbingInfoDisplayState_00741750();
double __fastcall FUN_00741760(int arg1);
byte __fastcall FUN_00741770(int arg1, int _edx, uint arg2, uint arg3);
void __fastcall FUN_00741830(int arg1, int _edx, uint arg2, uint arg3, char arg4);
void __fastcall FUN_00741890(int arg1, int _edx, uint arg2, uint arg3, char arg4);
void __fastcall FUN_007418f0(int arg1, int _edx, uint arg2, uint arg3, char arg4);
void __fastcall FUN_00741950(int arg1);
void __fastcall FUN_00741970(int arg1);
uint __fastcall FUN_00741ab0(int arg1, int _edx, uint arg2, uint arg3);
uint __fastcall FUN_00741af0(int arg1, int _edx, uint arg2, uint arg3);
uint __fastcall FUN_00741b30(int arg1, int _edx, uint arg2, uint arg3);
uint __fastcall FUN_00741c20(int arg1, int _edx, uint arg2, uint arg3);
uint __fastcall IsWholeCellHidden_00741C60(int arg1, int _edx, uint arg2, uint arg3);
void __fastcall FUN_00741de0(int arg1, int _edx, code *arg2, unsigned int arg3, ushort arg4);
void __fastcall FUN_00741e30(int arg1, int _edx, int *arg2, int arg3);
unsigned int __fastcall FUN_00741e90(int *arg1, int _edx, uint arg2, int *arg3);
int __fastcall FUN_00741f70(int *arg1);
void __fastcall FUN_00741f90(int arg1, int _edx, int *arg2, char arg3);
void  FUN_00742440(int arg1, int arg2, unsigned int arg3, unsigned int arg4, code *arg5, int arg6, int arg7, unsigned int arg8, int *arg9);
bool __fastcall FUN_00742590(int arg1, int _edx, unsigned int arg2, code *arg3);
void __fastcall FUN_007428e0(int arg1);
void __fastcall GetAltitudes_00742A00(int arg1, int _edx, int *arg2, unsigned int *arg3, int arg4, int arg5);
uint __fastcall FUN_00742f60(int arg1, int _edx, uint arg2, int arg3);
void __fastcall FUN_00743210(int arg1, int _edx, int arg2, code *arg3, unsigned int arg4, code *arg5, unsigned int arg6, ushort arg7);
void __fastcall FUN_00743460(int *arg1, int _edx, unsigned int arg2, unsigned int arg3, int *arg4, int *arg5, unsigned int arg6);
void __fastcall SetWaterSurfaceDisplayState_007434E0(int arg1, int _edx, char arg2);
void __fastcall FUN_00743840(int arg1);
void  FUN_00743990(int arg1);
void  FUN_007439d0(int arg1);
void  BeginLongTerrainOperation_00743B40();
uint __fastcall CellHasWater_00743FA0(int arg1, int _edx, uint arg2, uint arg3);
uint __fastcall CellHasLand_00744030(int arg1, int _edx, uint arg2, uint arg3);
void __fastcall FUN_007440c0(int arg1, int _edx, int *arg2);
void  EndLongTerrainOperation_007443A0();
void __fastcall FUN_007443c0(int arg1, int _edx, int *arg2, unsigned int *arg3, int arg4, int arg5);
double __fastcall FUN_00744620(int arg1, int _edx, float arg2, float arg3);
double __fastcall GetWaterLevel_00744980(int arg1, int _edx, uint arg2);
int FUN_00743380(...);
extern unsigned char DAT_00ab3b80;
extern unsigned char DAT_00ab3ba4;
extern unsigned char DAT_00b0d58c;
extern unsigned char DAT_00b0d5e0;
extern unsigned char DAT_00b0d610;
extern unsigned char DAT_00b0d698;
extern unsigned char DAT_00b0d69c;
extern unsigned char DAT_00b0d6a0;
extern unsigned char DAT_00b0d6a4;
extern unsigned char DAT_00b43ccc;
extern unsigned char DAT_00b43ddc;
extern unsigned char DAT_00b4bc20;
extern unsigned char DAT_00b4bc5c;
extern unsigned char DAT_00b4bc60;
extern unsigned char DAT_00b4bc90;
extern unsigned char DAT_00b4bc9c;
extern unsigned char DAT_00b4c670;

void __fastcall FlipInternalTriangulation_00741180(int arg1, int _edx, uint arg2, uint arg3, char arg4);
void __fastcall FlipExternalTriangulation_007411F0(int arg1, int _edx, uint arg2, uint arg3, char arg4);
double __fastcall FUN_007413c0(int arg1, int _edx, uint arg2);
double __fastcall FUN_007413e0(int arg1, int _edx, uint arg2, uint arg3);
double __fastcall FUN_007414a0(int arg1, int _edx, uint *arg2);
void __fastcall GetCellCornerAltitudes_007415F0(int arg1, int _edx, uint arg2, uint arg3, unsigned int *arg4);
int __fastcall FUN_00741680(int arg1, int _edx, uint arg2);
byte __fastcall FUN_00741710(int arg1, int _edx, uint arg2, uint arg3);
byte __fastcall FUN_00741770(int arg1, int _edx, uint arg2, uint arg3);
void __fastcall FUN_00741830(int arg1, int _edx, uint arg2, uint arg3, char arg4);
void __fastcall FUN_00741890(int arg1, int _edx, uint arg2, uint arg3, char arg4);
void __fastcall FUN_007418f0(int arg1, int _edx, uint arg2, uint arg3, char arg4);
void __fastcall FUN_00741950(int arg1);
void __fastcall FUN_00741970(int arg1);
uint __fastcall FUN_00741ab0(int arg1, int _edx, uint arg2, uint arg3);
uint __fastcall FUN_00741af0(int arg1, int _edx, uint arg2, uint arg3);
uint __fastcall FUN_00741b30(int arg1, int _edx, uint arg2, uint arg3);
uint __fastcall FUN_00741c20(int arg1, int _edx, uint arg2, uint arg3);
uint __fastcall IsWholeCellHidden_00741C60(int arg1, int _edx, uint arg2, uint arg3);
void __fastcall FUN_00741de0(int arg1, int _edx, code *arg2, unsigned int arg3, ushort arg4);
void __fastcall FUN_00741e30(int arg1, int _edx, int *arg2, int arg3);
unsigned int __fastcall FUN_00741e90(int *arg1, int _edx, uint arg2, int *arg3);
int __fastcall FUN_00741f70(int *arg1);
void __fastcall FUN_00741f90(int arg1, int _edx, int *arg2, char arg3);
void  FUN_00742440(int arg1, int arg2, unsigned int arg3, unsigned int arg4, code *arg5, int arg6, int arg7, unsigned int arg8, int *arg9);
bool __fastcall FUN_00742590(int arg1, int _edx, unsigned int arg2, code *arg3);
void __fastcall FUN_007428e0(int arg1);
void __fastcall GetAltitudes_00742A00(int arg1, int _edx, int *arg2, unsigned int *arg3, int arg4, int arg5);
uint __fastcall FUN_00742f60(int arg1, int _edx, uint arg2, int arg3);
void __fastcall FUN_00743210(int arg1, int _edx, int arg2, code *arg3, unsigned int arg4, code *arg5, unsigned int arg6, ushort arg7);
void __fastcall FUN_00743460(int *arg1, int _edx, unsigned int arg2, unsigned int arg3, int *arg4, int *arg5, unsigned int arg6);
void __fastcall SetWaterSurfaceDisplayState_007434E0(int arg1, int _edx, char arg2);
void __fastcall FUN_00743840(int arg1);
void  FUN_00743990(int arg1);
void  FUN_007439d0(int arg1);
uint __fastcall CellHasWater_00743FA0(int arg1, int _edx, uint arg2, uint arg3);
uint __fastcall CellHasLand_00744030(int arg1, int _edx, uint arg2, uint arg3);
void __fastcall FUN_007440c0(int arg1, int _edx, int *arg2);
void __fastcall FUN_007443c0(int arg1, int _edx, int *arg2, unsigned int *arg3, int arg4, int arg5);
double __fastcall FUN_00744620(int arg1, int _edx, float arg2, float arg3);
double __fastcall GetWaterLevel_00744980(int arg1, int _edx, uint arg2);

#pragma code_seg(".text$00741660")
void __fastcall FUN_00741660(int arg1, int _edx, unsigned int *arg2)
{
  arg2[1] = 0;
  *arg2 = 0;
  arg2[2] = *(unsigned int *)(arg1 + 0x28);
  arg2[3] = *(unsigned int *)(arg1 + 0x2c);
  return;
}

#pragma code_seg(".text$00741740")
unsigned char __fastcall FUN_00741740(int arg1)
{
  return *(unsigned char *)(arg1 + 0xdd);
}

#pragma code_seg(".text$00741750")
unsigned char  GetPlumbingInfoDisplayState_00741750()
{
  return DAT_00b4bc5c;
}

#pragma code_seg(".text$00741760")
double __fastcall FUN_00741760(int arg1)
{
  return (double)*(float *)(arg1 + 0x7c);
}

struct TerrainVertex
{
  float altitude;
  float normal[3];
  char unknown_0x10[0x14];
};

class cSTETerrain_007417D0
{
public:
  void GetVertexNormal(uint x, uint z, float *normal);
  void *GetView();
  void StartAccumulatingTextureUpdates();

  char unknown_0x00[0x38];
  uint vertexCountX;
  uint vertexCountZ;
  char unknown_0x40[0x2c];
  TerrainVertex *vertices;
  char unknown_0x70[0x50];
  bool accumulatingTextureUpdates;
  char unknown_0xc1[0x3];
  int updateMinX;
  int updateMinZ;
  int updateMaxX;
  int updateMaxZ;
  char unknown_0xd4[0x14];
  char *view;
};

#pragma code_seg(".text$007417D0")
void cSTETerrain_007417D0::GetVertexNormal(uint x, uint z, float *normal)
{
  if ((x < vertexCountX) && (z < vertexCountZ)) {
    const float *source = vertices[vertexCountX * z + x].normal;
    normal[0] = source[0];
    normal[1] = source[1];
    normal[2] = source[2];
  }
}

#pragma code_seg(".text$00741810")
void *cSTETerrain_007417D0::GetView()
{
  if (view != 0) {
    return view + 0xc; // an interface part of the view
  }
  return 0;
}

#pragma code_seg(".text$007420B0")
void cSTETerrain_007417D0::StartAccumulatingTextureUpdates()
{
  if (!accumulatingTextureUpdates) {
    updateMinZ = 0x7fffffff;
    updateMinX = 0x7fffffff;
    accumulatingTextureUpdates = true;
    updateMaxZ = 0x80000000;
    updateMaxX = 0x80000000;
  }
}

#pragma code_seg(".text$00743B40")
void  BeginLongTerrainOperation_00743B40()
{
  FUN_00743380(kSC4MessageLongTerrainOperationBegin,0,0,0,0);
  return;
}

#pragma code_seg(".text$007443A0")
void  EndLongTerrainOperation_007443A0()
{
  FUN_00743380(kSC4MessageLongTerrainOperationEnd,0,0,0,0);
  return;
}
#pragma code_seg()
