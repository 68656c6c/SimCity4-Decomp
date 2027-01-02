#include "cSC4City.h"
typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
void __fastcall FUN_00640ef0(int *arg1, int _edx, int *arg2, int *arg3);
int  FUN_006412b0(int arg1, int arg2, int arg3);
bool __fastcall FUN_00641310(int arg1, int _edx, uint arg2);
void  FUN_00641b60(int *arg1, unsigned int arg2);
void __fastcall FUN_00641bf0(int *arg1);
int * __fastcall FUN_00641c40(int *arg1, int _edx, int *arg2);
int __fastcall FUN_00641f70(int arg1);
void __fastcall FUN_006421d0(int arg1);
double __fastcall FUN_006444f0(int arg1, int _edx, float arg2);
unsigned int __fastcall QueryInterface_00644F40(int *arg1, int _edx, uint arg2, int *arg3);
uint  FUN_00645090(int *arg1, int *arg2);
int *  FUN_00645180(int *arg1, int *arg2, int *arg3);
void __fastcall EnterUI_00645310(int arg1);
void __fastcall LeaveUI_00645340(int arg1);
unsigned int __fastcall DoWinProcMessage_00647000(int *arg1, int _edx, unsigned int arg2, int *arg3);
unsigned char __fastcall Init_006471C0(int *arg1);
void  FUN_006471f0();
void  FUN_00647230();
unsigned int  FUN_006472d0();
unsigned int __fastcall FUN_006474f0(int arg1);
void __fastcall FUN_00647530(int arg1, int _edx, int *arg2);
void __fastcall RecomputeEdgesFromAllTypes(int arg1);
void __fastcall FUN_00647850(int arg1);
void __fastcall FUN_006479b0(int arg1);
unsigned int * __fastcall FUN_00647a20(int arg1, int _edx, uint arg2);
uint * __fastcall FUN_00647a60(int arg1, int _edx, uint *arg2);
void  FUN_00647b40();
void __fastcall FUN_00647e60(unsigned int arg1, int _edx, int *arg2);
int __fastcall FUN_00648000(int arg1);
int FUN_00645570(...);
extern unsigned char DAT_00a829b0;
extern unsigned char DAT_00aa8eec;
extern unsigned char DAT_00aa8ef8;
extern unsigned char DAT_00aa8f04;
extern unsigned char DAT_00aa8f10;
extern unsigned char DAT_00aa8f1c;
extern unsigned char DAT_00aa8f28;
extern unsigned char DAT_00aa8f34;
extern unsigned char DAT_00aa8f40;
extern unsigned char DAT_00aa9450;
extern unsigned char DAT_00b0b574;
extern unsigned char DAT_00b43cb8;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b452b4;
extern unsigned char DAT_00b452b8;
extern unsigned char DAT_00b452c8;
extern unsigned char DAT_00b460dc;
extern unsigned char DAT_00b460e0;
extern unsigned char DAT_00bb0000;
extern unsigned char DAT_00bb0200;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00a82a20;
extern unsigned char PTR_FUN_00aa8eb4;
extern unsigned char PTR_FUN_00aa9104;
extern unsigned char PTR_FUN_00aa9118;
extern unsigned char PTR_FUN_00aa9128;
extern unsigned char PTR_FUN_00aa9140;
extern unsigned char PTR_FUN_00aa9198;
extern unsigned char PTR_FUN_00aa91e4;
extern unsigned char PTR_FUN_00aa91e8;
extern unsigned char PTR_FUN_00aa9200;
extern unsigned char PTR_FUN_00aa9264;
extern unsigned char PTR_FUN_00aa9280;
extern unsigned char PTR_FUN_00aa9308;
extern unsigned char PTR_PTR_00a81174;
extern unsigned char PTR_PTR_00a83524;
extern unsigned char PTR_PTR_00aa1f38;
extern unsigned char PTR_PTR_00aa8c58;
extern unsigned char PTR_PTR_00aa90c0;

void __fastcall FUN_00640ef0(int *arg1, int _edx, int *arg2, int *arg3);
int  FUN_006412b0(int arg1, int arg2, int arg3);
bool __fastcall FUN_00641310(int arg1, int _edx, uint arg2);
void  FUN_00641b60(int *arg1, unsigned int arg2);
void __fastcall FUN_00641bf0(int *arg1);
int * __fastcall FUN_00641c40(int *arg1, int _edx, int *arg2);
int __fastcall FUN_00641f70(int arg1);
void __fastcall FUN_006421d0(int arg1);
double __fastcall FUN_006444f0(int arg1, int _edx, float arg2);
unsigned int __fastcall QueryInterface_00644F40(int *arg1, int _edx, uint arg2, int *arg3);
uint  FUN_00645090(int *arg1, int *arg2);
int *  FUN_00645180(int *arg1, int *arg2, int *arg3);
void __fastcall EnterUI_00645310(int arg1);
void __fastcall LeaveUI_00645340(int arg1);
unsigned int __fastcall DoWinProcMessage_00647000(int *arg1, int _edx, unsigned int arg2, int *arg3);
unsigned char __fastcall Init_006471C0(int *arg1);
void  FUN_006471f0();
void  FUN_00647230();
unsigned int __fastcall FUN_006474f0(int arg1);
void __fastcall FUN_00647530(int arg1, int _edx, int *arg2);
void __fastcall FUN_00647850(int arg1);
void __fastcall FUN_006479b0(int arg1);
unsigned int * __fastcall FUN_00647a20(int arg1, int _edx, uint arg2);
uint * __fastcall FUN_00647a60(int arg1, int _edx, uint *arg2);
void  FUN_00647b40();
void __fastcall FUN_00647e60(unsigned int arg1, int _edx, int *arg2);
int __fastcall FUN_00648000(int arg1);

class cISC4VehicleManager;

class cSC4NetworkToolUI_00644FC0
{
public:
  bool IsActive();
  void AttachToView(void *newView);

  char unknown_0x00[0x1c];
  void *view;
  char unknown_0x20[0x5];
  bool active;
};

#pragma code_seg(".text$00644FC0")
bool cSC4NetworkToolUI_00644FC0::IsActive()
{
  return active;
}

#pragma code_seg(".text$006457C0")
void cSC4NetworkToolUI_00644FC0::AttachToView(void *newView)
{
  FUN_00645570();
  view = newView;
}

#pragma code_seg(".text$006472D0")
unsigned int  FUN_006472d0()
{
  return 0x8a4bd52b;
}

class cSC4City_00647570
{
public:
  cISC4VehicleManager *GetVehicleManager() const;

  char unknown_0x000[0x1d0];
  cISC4VehicleManager *mVehicleManager;
};

#pragma code_seg(".text$00647570")
cISC4VehicleManager *cSC4City_00647570::GetVehicleManager() const
{
  return mVehicleManager;
}

#pragma code_seg(".text$00647830")
void __fastcall RecomputeEdgesFromAllTypes(int arg1)
{
  uint u1;
  uint *pu2;
  int i3;
  
  u1 = 0;
  pu2 = (uint *)(arg1 + 0x18);
  i3 = 0xd;
  do {
    u1 = u1 | *pu2;
    pu2 = pu2 + 1;
    i3 = i3 + -1;
  } while (i3 != 0);
  *(uint *)(arg1 + 0x4c) = u1;
  return;
}
#pragma code_seg()
