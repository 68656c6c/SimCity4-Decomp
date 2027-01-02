#include "cRZString.h"
#include "cSTEOverlayManager.h"
typedef unsigned int uint; typedef unsigned char byte;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
unsigned char __fastcall FUN_0072d440(int *arg1, int _edx, int arg2, int arg3, int arg4, int *arg5, int arg6);
int * __fastcall FUN_0072f850(int *arg1, int _edx, int *arg2);
void __fastcall FUN_0072fe10(int arg1, int _edx, unsigned int arg2, unsigned int arg3, uint arg4);
void __fastcall FUN_00730ba0(int *arg1, int _edx, int *arg2, int arg3);
void __fastcall FUN_00731c80(int arg1);
void __fastcall FUN_00731f60(int arg1, int _edx, int *arg2);
void  FUN_00732830(int arg1);
void __fastcall FUN_00733450(int arg1, int _edx, int arg2, uint arg3, unsigned int arg4);
void  FUN_00734000(unsigned int arg1);
void  FUN_00734580(int arg1);
void  FUN_00734600(int arg1);
void __fastcall FUN_007347c0(int arg1, int _edx, unsigned char arg2, unsigned char arg3, unsigned char arg4);
void  FUN_007347f0();
void  FUN_00734800();
void  FUN_00734810();
void  FUN_00734820();
void  FUN_00734830();
void  FUN_00734840();
unsigned int * __fastcall FUN_00734860(int arg1);
void  FUN_007348b0();
void  FUN_007348c0();
unsigned int __fastcall FUN_00734ad0(unsigned int arg1, int _edx, byte arg2);
unsigned int  FUN_00734b10(int *arg1, int *arg2);
unsigned int  FUN_00734d30(int *arg1, int *arg2);
unsigned int  FUN_00734d90(int *arg1, int *arg2);
unsigned char  FUN_00735290();
void  FUN_00735350(unsigned int *arg1, unsigned int *arg2, unsigned int *arg3);
void  FUN_00735380(float *arg1, int *arg2);
unsigned int __fastcall FUN_00735480(int *arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5, unsigned int arg6);
void __fastcall FUN_007354e0(int arg1, int _edx, float *arg2, unsigned int arg3, unsigned int arg4, float *arg5, int *arg6);
void __fastcall FUN_007356d0(int arg1, int _edx, unsigned int arg2, unsigned int *arg3);
void __fastcall FUN_00735720(int arg1, int _edx, unsigned int arg2, unsigned int *arg3);
void  FUN_00735d10(unsigned int *arg1, int arg2, unsigned int *arg3);
void __fastcall FUN_00735f40(int arg1);
unsigned int __fastcall FUN_00736100(int arg1, int _edx, int *arg2);
int FUN_00734680(...);
extern unsigned char DAT_00ab3680;
extern unsigned char DAT_00ab36c4;
extern unsigned char DAT_00ab36c8;
extern unsigned char DAT_00ab36cc;
extern unsigned char DAT_00ab36d0;
extern unsigned char DAT_00ab3780;
extern unsigned char DAT_00b0d4e4;
extern unsigned char DAT_00b0d4e8;
extern unsigned char DAT_00b0d4ec;
extern unsigned char DAT_00b43cc4;
extern unsigned char DAT_00b4b391;
extern unsigned char PTR_FUN_00a86364;
extern unsigned char PTR_FUN_00ab3794;
extern unsigned char PTR_FUN_00ab37ac;
extern unsigned char PTR_FUN_00ab37c0;
extern unsigned char PTR_FUN_00ab3830;
extern unsigned char PTR_FUN_00ab3868;
extern unsigned char PTR_FUN_00ab3884;
extern unsigned char PTR_FUN_00ab3894;
extern unsigned char PTR_FUN_00ab38a4;
extern unsigned char PTR_PTR_00a80784;
extern unsigned char PTR_PTR_00a81174;
extern unsigned char PTR_PTR_00ab3710;

unsigned char __fastcall FUN_0072d440(int *arg1, int _edx, int arg2, int arg3, int arg4, int *arg5, int arg6);
int * __fastcall FUN_0072f850(int *arg1, int _edx, int *arg2);
void __fastcall FUN_0072fe10(int arg1, int _edx, unsigned int arg2, unsigned int arg3, uint arg4);
void __fastcall FUN_00730ba0(int *arg1, int _edx, int *arg2, int arg3);
void __fastcall FUN_00731c80(int arg1);
void __fastcall FUN_00731f60(int arg1, int _edx, int *arg2);
void  FUN_00732830(int arg1);
void __fastcall FUN_00733450(int arg1, int _edx, int arg2, uint arg3, unsigned int arg4);
void  FUN_00734000(unsigned int arg1);
void  FUN_00734580(int arg1);
void  FUN_00734600(int arg1);
void  FUN_007347f0();
void  FUN_00734800();
void  FUN_00734810();
void  FUN_00734820();
void  FUN_00734830();
void  FUN_00734840();
unsigned int * __fastcall FUN_00734860(int arg1);
void  FUN_007348b0();
void  FUN_007348c0();
unsigned int  FUN_00734b10(int *arg1, int *arg2);
unsigned int  FUN_00734d30(int *arg1, int *arg2);
unsigned int  FUN_00734d90(int *arg1, int *arg2);
unsigned char  FUN_00735290();
void  FUN_00735350(unsigned int *arg1, unsigned int *arg2, unsigned int *arg3);
void  FUN_00735380(float *arg1, int *arg2);
unsigned int __fastcall FUN_00735480(int *arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5, unsigned int arg6);
void __fastcall FUN_007354e0(int arg1, int _edx, float *arg2, unsigned int arg3, unsigned int arg4, float *arg5, int *arg6);
void __fastcall FUN_007356d0(int arg1, int _edx, unsigned int arg2, unsigned int *arg3);
void __fastcall FUN_00735720(int arg1, int _edx, unsigned int arg2, unsigned int *arg3);
void  FUN_00735d10(unsigned int *arg1, int arg2, unsigned int *arg3);
void __fastcall FUN_00735f40(int arg1);
unsigned int __fastcall FUN_00736100(int arg1, int _edx, int *arg2);

#pragma code_seg(".text$007347C0")
void __fastcall FUN_007347c0(int arg1, int _edx, unsigned char arg2, unsigned char arg3, unsigned char arg4)
{
  *(unsigned char *)(arg1 + 0x9b) = arg2;
  *(unsigned char *)(arg1 + 0x9a) = arg3;
  *(unsigned char *)(arg1 + 0x9c) = arg4;
  return;
}

#pragma code_seg(".text$00734AD0")
unsigned int __fastcall FUN_00734ad0(unsigned int arg1, int _edx, byte arg2)
{
  FUN_00734680();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}

#pragma code_seg(".text$007352A0")
void cSTEOverlayManager::GetStatsString(cRZString &text)
{
  static_cast<cIGZString &>(text).Sprintf("%d decals, %d shadows", drawnDecalCount, drawnShadowCount);
}
#pragma code_seg(".text$00736210")
template <> void cSC4SlotArray<cSTEOverlayManager::cDecal>::RemoveSlot(uint32_t index)
{
  if (slots[index].next == -1)
  {
    slots[index].next = 0;
    if (lastFree != -1)
      slots[lastFree].next = index;
    else
      firstFree = index;
    lastFree = index;
  }
}
#pragma code_seg()
