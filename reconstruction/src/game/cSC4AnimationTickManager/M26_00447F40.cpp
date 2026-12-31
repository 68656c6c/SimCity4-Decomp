#include "cIGZApp.h"
#include "cGZApp.h"
#include "cIGZSystemService.h"
typedef unsigned int uint;
typedef int code(...);
unsigned int __fastcall FUN_00447e60(int *arg1, int _edx, uint arg2, int *arg3);
void __fastcall PauseAnimationSystem_00447EE0(int arg1, int _edx, char arg2);
void __fastcall StepAnimationSystem_00447F70(int *arg1);
void __fastcall FUN_00447f90(int arg1, int _edx, char arg2, unsigned int arg3);
unsigned int __fastcall Init_00448010(int arg1);
void __fastcall FUN_004480b0(int arg1, int _edx, int *arg2);
int * __fastcall FUN_00448230(int *arg1);
bool __fastcall FUN_00448650(int arg1, int _edx, int *arg2);
void __fastcall FUN_00448730(int *arg1);
unsigned char * __fastcall FUN_00449010(unsigned char *arg1);
unsigned int __fastcall FUN_00449250(int *arg1, int _edx, int arg2, int *arg3);
void __fastcall FUN_004493b0(int arg1);
unsigned int  FUN_00449500(unsigned int arg1);
bool __fastcall FUN_00449550(int arg1);
void  FUN_00449780(int *arg1, int *arg2, int *arg3, int *arg4);
void  FUN_004497c0(unsigned char *arg1, unsigned char *arg2, unsigned char *arg3);
unsigned int __fastcall FUN_004498c0(int arg1);
void  FUN_004499d0(unsigned int arg1, unsigned int arg2);
unsigned int * __fastcall FUN_0044a490(unsigned int *arg1, int _edx, unsigned int arg2);
int __fastcall FUN_0044aa00(int *arg1, int _edx, unsigned int arg2, uint arg3);
/* WARNING: Removing unreachable block (ram,0x0044b64b) */ unsigned int __fastcall GetRegionalCity_0044B620(int arg1);
int FUN_0047c1a0(...);
extern unsigned char DAT_00a829b0;
extern unsigned char DAT_00b43ca8;
extern unsigned char DAT_00b43ccc;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00a82a20;
extern unsigned char PTR_FUN_00a866ec;
extern unsigned char PTR_FUN_00a86704;
extern unsigned char PTR_FUN_00a86738;
extern unsigned char PTR_FUN_00a86750;
extern unsigned char PTR_FUN_00a86760;
extern unsigned char PTR_FUN_00a86a68;
extern unsigned char PTR_FUN_00a86aa4;
extern unsigned char PTR_FUN_00a86abc;
extern unsigned char PTR_FUN_00a86af0;
extern unsigned char PTR_FUN_00a86c0c;
extern unsigned char PTR_FUN_00a86c1c;
extern unsigned char PTR_FUN_00a86c2c;
extern unsigned char PTR_FUN_00a86c68;
extern unsigned char PTR_PTR_00a80784;
extern unsigned char PTR_PTR_00a81174;
extern unsigned char PTR_PTR_00a866a8;

unsigned int __fastcall FUN_00447e60(int *arg1, int _edx, uint arg2, int *arg3);
void __fastcall PauseAnimationSystem_00447EE0(int arg1, int _edx, char arg2);
void __fastcall StepAnimationSystem_00447F70(int *arg1);
void __fastcall FUN_00447f90(int arg1, int _edx, char arg2, unsigned int arg3);
unsigned int __fastcall Init_00448010(int arg1);
void __fastcall FUN_004480b0(int arg1, int _edx, int *arg2);
bool __fastcall FUN_00448650(int arg1, int _edx, int *arg2);
void __fastcall FUN_00448730(int *arg1);
unsigned char * __fastcall FUN_00449010(unsigned char *arg1);
unsigned int __fastcall FUN_00449250(int *arg1, int _edx, int arg2, int *arg3);
void __fastcall FUN_004493b0(int arg1);
unsigned int  FUN_00449500(unsigned int arg1);
void  FUN_00449780(int *arg1, int *arg2, int *arg3, int *arg4);
void  FUN_004497c0(unsigned char *arg1, unsigned char *arg2, unsigned char *arg3);
unsigned int __fastcall FUN_004498c0(int arg1);
void  FUN_004499d0(unsigned int arg1, unsigned int arg2);
unsigned int * __fastcall FUN_0044a490(unsigned int *arg1, int _edx, unsigned int arg2);
int __fastcall FUN_0044aa00(int *arg1, int _edx, unsigned int arg2, uint arg3);
/* WARNING: Removing unreachable block (ram,0x0044b64b) */ unsigned int __fastcall GetRegionalCity_0044B620(int arg1);

class cSC4AnimationTickManager_00447F40
{
public:
  void SetMinAndMaxTickTimeDeltas(uint minDelta, uint maxDelta);

  char unknown_0x00[0x50];
  uint minTickTimeDelta;
  uint maxTickTimeDelta;
};

#pragma code_seg(".text$00447F40")
void cSC4AnimationTickManager_00447F40::SetMinAndMaxTickTimeDeltas(uint minDelta, uint maxDelta)
{
  minTickTimeDelta = minDelta;
  maxTickTimeDelta = maxDelta;
  if (minDelta == 0) {
    minTickTimeDelta = 1;
  }
  if (maxDelta < minTickTimeDelta) {
    maxTickTimeDelta = minTickTimeDelta;
  }
}

#pragma code_seg(".text$00448230")
int * __fastcall FUN_00448230(int *arg1)
{
  int i1;
  
  i1 = *(int *)*arg1;
  if (i1 == 0) {
    i1 = FUN_0047c1a0();
  }
  *arg1 = i1;
  return arg1;
}

#pragma code_seg(".text$00449550")
bool __fastcall FUN_00449550(int arg1)
{
  return *(int *)(arg1 + 8) != 0;
}

#pragma code_seg(".text$0044B490")
cIGZSystemService *cGZApp::AsIGZSystemService()
{
  return this;
}
#pragma code_seg()
