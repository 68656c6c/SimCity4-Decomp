#include "SC4MessageIDs.h"
typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
unsigned char  FUN_0049c7c0();
unsigned int  FUN_0049c7e0(int arg1);
void  FUN_0049c800(unsigned short *arg1, unsigned short *arg2, unsigned short *arg3);
void __fastcall FUN_0049c820(int arg1, int _edx, int *arg2);
void __fastcall FUN_0049c860(int arg1, int _edx, int arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5);
void  ReadTuningParameters_0049C9B0();
unsigned int  FUN_0049caf0(int arg1);
void __fastcall GoToEndState(int *arg1);
void __fastcall StartSmokeScreenFormingState_0049CD90(int arg1);
void __fastcall FUN_0049ce20(int *arg1, int _edx, int arg2);
void __fastcall FUN_0049cf50(unsigned char *arg1);
void  FUN_0049d0c0(unsigned int arg1);
unsigned int __fastcall FUN_0049d910(int *arg1, int _edx, uint arg2, int *arg3);
void  GetOccupantManagerCellSizes_0049D990(unsigned int *arg1, unsigned int *arg2);
void  FUN_0049d9b0(unsigned int *arg1, unsigned int *arg2);
void  FUN_0049d9f0(int arg1, int arg2, int *arg3, int *arg4);
void  FUN_0049da10(int arg1, int arg2, int *arg3, int *arg4);
void  FUN_0049da30(unsigned int arg1, int arg2, int *arg3, int *arg4);
void  FUN_0049da50(int arg1, int arg2, int *arg3, int *arg4);
void  FUN_0049da80(int arg1, int arg2, float *arg3, float *arg4);
void  FUN_0049daf0(int arg1, int arg2, float *arg3, float *arg4);
void  FUN_0049db20(int arg1, int arg2, float *arg3, float *arg4);
void __fastcall FUN_0049db50(int arg1, int _edx, unsigned int *arg2, unsigned int *arg3, int *arg4, int *arg5);
int  FUN_0049dba0(int arg1, int arg2, int *arg3, int *arg4);
void  FUN_0049dec0(int *arg1, int *arg2);
void  FUN_0049df00(int *arg1, int *arg2, int *arg3, int *arg4);
int __fastcall FUN_0049df80(int arg1);
int __fastcall FUN_0049dfb0(int *arg1);
unsigned int __fastcall FUN_0049e000(int *arg1);
unsigned int __fastcall FUN_0049e050(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void  FUN_0049e0e0(float arg1, float arg2, int *arg3, int *arg4);
void  FUN_0049e150(float arg1, float arg2, int *arg3, int *arg4);
int FUN_0049ca70(...);
extern unsigned char DAT_00b09530;
extern unsigned char DAT_00b09534;
extern unsigned char DAT_00b21734;
extern unsigned char DAT_00b21738;
extern unsigned char DAT_00b43ca8;
extern unsigned char PTR_FUN_00a86364;
extern unsigned char PTR_FUN_00a8f6c4;
extern unsigned char PTR_FUN_00a8f6d8;
extern unsigned char PTR_PTR_00a81174;

unsigned int  FUN_0049c7e0(int arg1);
void __fastcall FUN_0049c820(int arg1, int _edx, int *arg2);
void __fastcall FUN_0049c860(int arg1, int _edx, int arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5);
void  ReadTuningParameters_0049C9B0();
unsigned int  FUN_0049caf0(int arg1);
void __fastcall StartSmokeScreenFormingState_0049CD90(int arg1);
void __fastcall FUN_0049ce20(int *arg1, int _edx, int arg2);
void __fastcall FUN_0049cf50(unsigned char *arg1);
void  FUN_0049d0c0(unsigned int arg1);
unsigned int __fastcall FUN_0049d910(int *arg1, int _edx, uint arg2, int *arg3);
void  GetOccupantManagerCellSizes_0049D990(unsigned int *arg1, unsigned int *arg2);
void  FUN_0049d9b0(unsigned int *arg1, unsigned int *arg2);
void  FUN_0049d9f0(int arg1, int arg2, int *arg3, int *arg4);
void  FUN_0049da10(int arg1, int arg2, int *arg3, int *arg4);
void  FUN_0049da30(unsigned int arg1, int arg2, int *arg3, int *arg4);
void  FUN_0049da50(int arg1, int arg2, int *arg3, int *arg4);
void  FUN_0049da80(int arg1, int arg2, float *arg3, float *arg4);
void  FUN_0049daf0(int arg1, int arg2, float *arg3, float *arg4);
void  FUN_0049db20(int arg1, int arg2, float *arg3, float *arg4);
int  FUN_0049dba0(int arg1, int arg2, int *arg3, int *arg4);
void  FUN_0049dec0(int *arg1, int *arg2);
void  FUN_0049df00(int *arg1, int *arg2, int *arg3, int *arg4);
int __fastcall FUN_0049df80(int arg1);
int __fastcall FUN_0049dfb0(int *arg1);
unsigned int __fastcall FUN_0049e000(int *arg1);
unsigned int __fastcall FUN_0049e050(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void  FUN_0049e0e0(float arg1, float arg2, int *arg3, int *arg4);
void  FUN_0049e150(float arg1, float arg2, int *arg3, int *arg4);

#pragma code_seg(".text$0049C7C0")
unsigned char  FUN_0049c7c0()
{
  if (DAT_00b21738 != '\0') {
    DAT_00b21738 = '\0';
  }
  return 1;
}

#pragma code_seg(".text$0049C800")
void  FUN_0049c800(unsigned short *arg1, unsigned short *arg2, unsigned short *arg3)
{
  for (; arg1 != arg2; arg1 = arg1 + 1) {
    *arg1 = *arg3;
  }
  return;
}

#pragma code_seg(".text$0049CC30")
void __fastcall GoToEndState(int *arg1)
{
  if (arg1[0x11] != 4) {
    arg1[0x11] = 4;
    (**(code **)(*arg1 + 0x6c))();
    FUN_0049ca70(kSC4MessageCityObliterationSceneEnded,0,0,0);
  }
  return;
}

class cSC4NeighborDeal_0049D9D0
{
public:
  void GetRegionCellOnOtherSideOfConnection(uint *x, uint *z);

  char unknown_0x00[0x24];
  uint otherSideCellX;
  uint otherSideCellZ;
};

#pragma code_seg(".text$0049D9D0")
void cSC4NeighborDeal_0049D9D0::GetRegionCellOnOtherSideOfConnection(uint *x, uint *z)
{
  *x = otherSideCellX;
  *z = otherSideCellZ;
}

#pragma code_seg(".text$0049DB50")
void __fastcall FUN_0049db50(int arg1, int _edx, unsigned int *arg2, unsigned int *arg3, int *arg4, int *arg5)
{
  *arg2 = 0x40;
  *arg3 = 0x40;
  *arg4 = *(int *)(arg1 + 0x24) + 0x3f;
  *arg5 = *(int *)(arg1 + 0x28) + 0x3f;
  return;
}
#pragma code_seg()
