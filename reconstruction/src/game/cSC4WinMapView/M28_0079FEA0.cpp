typedef unsigned int uint; typedef unsigned char byte;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
/* WARNING: Removing unreachable block (ram,0x0079fb71) */ void __fastcall FUN_0079fb20(int arg1);
void __fastcall FUN_0079fb90(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_0079fbd0(int *arg1, int _edx, int *arg2, int arg3, int arg4, int *arg5, int arg6);
unsigned int  FUN_0079fea0();
void  FUN_007a0380();
void  FUN_007a0390();
void  FUN_007a03a0();
void  FUN_007a03b0();
void  FUN_007a03c0();
void  FUN_007a03d0();
void  FUN_007a03f0();
void  FUN_007a0400();
void  FUN_007a0410();
void __fastcall FUN_007a04a0(int arg1);
void __fastcall FUN_007a0f30(int *arg1, int _edx, unsigned int arg2, int arg3);
void __fastcall FUN_007a0fa0(int *arg1, int _edx, unsigned int arg2, int arg3);
void __fastcall FUN_007a0fe0(int *arg1, int _edx, unsigned int arg2, int arg3);
void  FUN_007a1020(int *arg1, int arg2, int arg3, int arg4, byte arg5, int arg6, int arg7);
void  FUN_007a1120(int *arg1, int arg2, int arg3, int arg4, byte arg5, int arg6, int arg7);
void __fastcall FUN_007a12d0(int arg1, int _edx, unsigned int arg2);
int * __fastcall FUN_007a1310(int *arg1, int _edx, int arg2);
void __fastcall UpdateOccupancyMap_007A2080(int arg1, int _edx, int *arg2);
void __fastcall FUN_007a6220(int arg1, int _edx, int arg2);
void __fastcall FUN_007a64d0(int *arg1);
unsigned int  GZCOM_cSC4WinMiniMapCLSID();
unsigned int  FUN_007a6590(int *arg1);
void  FUN_007a65d0(unsigned int arg1, int arg2, int *arg3, int *arg4);
unsigned char __fastcall FUN_007a6690(int arg1);
void __fastcall FUN_007a66c0(int arg1);
void  FUN_007a6a70(unsigned int *arg1, int arg2, unsigned int *arg3, int arg4, uint arg5, int arg6);
void  Downsample4_007A6AD0(uint *arg1, int arg2, uint *arg3, int arg4, int arg5, int arg6);
void  FUN_007a6bd0(uint *arg1, int arg2, uint *arg3, int arg4, int arg5, int arg6);
void  FUN_007a6e60(unsigned int *arg1, int arg2, unsigned int *arg3, int arg4, uint arg5, uint arg6);
void  FUN_007a6ee0(unsigned int *arg1, int arg2, unsigned int *arg3, int arg4, uint arg5, uint arg6);
void  FUN_007a6fb0(short *arg1, int arg2, uint *arg3, int arg4, uint arg5, uint arg6);
void __fastcall FUN_007a7080(int arg1, int _edx, int *arg2);
void __fastcall FUN_007a70e0(int arg1, int _edx, uint arg2);
void __fastcall FUN_007a7120(int arg1, int _edx, uint arg2, uint arg3);
int ResetDataView_007A5610(...);
int FUN_00910003(...);
extern unsigned char DAT_00000008;
extern unsigned char DAT_000003e8;
extern unsigned char DAT_00ab82d8;
extern unsigned char DAT_00b43ccc;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43dd0;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00a879c4;
extern unsigned char PTR_FUN_00a879e0;
extern unsigned char PTR_FUN_00ab7e2c;
extern unsigned char PTR_FUN_00ab7e44;
extern unsigned char PTR_FUN_00ab7e60;
extern unsigned char PTR_FUN_00ab7ee0;
extern unsigned char PTR_FUN_00ab8140;
extern unsigned char PTR_FUN_00ab8150;
extern unsigned char PTR_PTR_00a80784;
extern unsigned char PTR_PTR_00a81174;
extern unsigned char PTR_PTR_00ab7e14;

/* WARNING: Removing unreachable block (ram,0x0079fb71) */ void __fastcall FUN_0079fb20(int arg1);
void __fastcall FUN_0079fb90(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_0079fbd0(int *arg1, int _edx, int *arg2, int arg3, int arg4, int *arg5, int arg6);
void  FUN_007a0380();
void  FUN_007a0390();
void  FUN_007a03a0();
void  FUN_007a03b0();
void  FUN_007a03c0();
void  FUN_007a03d0();
void  FUN_007a03f0();
void  FUN_007a0400();
void  FUN_007a0410();
void __fastcall FUN_007a04a0(int arg1);
void __fastcall FUN_007a0f30(int *arg1, int _edx, unsigned int arg2, int arg3);
void __fastcall FUN_007a0fa0(int *arg1, int _edx, unsigned int arg2, int arg3);
void __fastcall FUN_007a0fe0(int *arg1, int _edx, unsigned int arg2, int arg3);
void  FUN_007a1020(int *arg1, int arg2, int arg3, int arg4, byte arg5, int arg6, int arg7);
void  FUN_007a1120(int *arg1, int arg2, int arg3, int arg4, byte arg5, int arg6, int arg7);
void __fastcall FUN_007a12d0(int arg1, int _edx, unsigned int arg2);
int * __fastcall FUN_007a1310(int *arg1, int _edx, int arg2);
void __fastcall UpdateOccupancyMap_007A2080(int arg1, int _edx, int *arg2);
void __fastcall FUN_007a6220(int arg1, int _edx, int arg2);
void __fastcall FUN_007a64d0(int *arg1);
unsigned int  FUN_007a6590(int *arg1);
void  FUN_007a65d0(unsigned int arg1, int arg2, int *arg3, int *arg4);
unsigned char __fastcall FUN_007a6690(int arg1);
void  FUN_007a6a70(unsigned int *arg1, int arg2, unsigned int *arg3, int arg4, uint arg5, int arg6);
void  Downsample4_007A6AD0(uint *arg1, int arg2, uint *arg3, int arg4, int arg5, int arg6);
void  FUN_007a6bd0(uint *arg1, int arg2, uint *arg3, int arg4, int arg5, int arg6);
void  FUN_007a6e60(unsigned int *arg1, int arg2, unsigned int *arg3, int arg4, uint arg5, uint arg6);
void  FUN_007a6ee0(unsigned int *arg1, int arg2, unsigned int *arg3, int arg4, uint arg5, uint arg6);
void  FUN_007a6fb0(short *arg1, int arg2, uint *arg3, int arg4, uint arg5, uint arg6);
void __fastcall FUN_007a7080(int arg1, int _edx, int *arg2);
void __fastcall FUN_007a70e0(int arg1, int _edx, uint arg2);
void __fastcall FUN_007a7120(int arg1, int _edx, uint arg2, uint arg3);

#pragma code_seg(".text$0079FEA0")
unsigned int  FUN_0079fea0()
{
  return 0xca0e3852;
}

class cSC4WinMapView_007A6270
{
public:
  void SetBaseView(uint newBaseView);

  char unknown_0x000[0x9d4];
  uint baseView;
};

#pragma code_seg(".text$007A6270")
void cSC4WinMapView_007A6270::SetBaseView(uint newBaseView)
{
  baseView = newBaseView;
  ResetDataView_007A5610();
}

#pragma code_seg(".text$007A6580")
unsigned int  GZCOM_cSC4WinMiniMapCLSID()
{
  return 0xca318388;
}

#pragma code_seg(".text$007A66C0")
void __fastcall FUN_007a66c0(int arg1)
{
  FUN_00910003(arg1 + 0x120,0xffffffff,0x10);
  *(unsigned char *)(arg1 + 0xfd) = 1;
  *(unsigned char *)(arg1 + 0xfe) = 1;
  return;
}

// Offsets are counted from the interface part at +216 of the object, where "this" points.
class cSC4WinMiniMap_007A70C0
{
public:
  void SetDefaultZoneColorToTrans();

  char unknown_0x00[0x30];
  uint *zoneColors;
  uint *zoneColorsEnd;
};

#pragma code_seg(".text$007A70C0")
void cSC4WinMiniMap_007A70C0::SetDefaultZoneColorToTrans()
{
  uint *end = zoneColorsEnd;
  for (uint *color = zoneColors; color != end; color = color + 1) {
    *color = 0;
  }
}
#pragma code_seg()
