#include "cSC4FireProtectionSimulator.h"

unsigned char __fastcall FUN_006aac70(int arg1);
unsigned int __fastcall FUN_006aaeb0(int arg1);
unsigned long long __fastcall GetSecondaryInfoField(int arg1);
void __fastcall SetSecondaryInfoField(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
unsigned long long __fastcall FUN_006aaef0(int arg1);
unsigned long long __fastcall FUN_006aaf00(int arg1);
unsigned char __fastcall FUN_006aaf40(int arg1);
unsigned int  FUN_006ac540();
unsigned int  FUN_006ae380();

#pragma code_seg(".text$006AAC70")
unsigned char __fastcall FUN_006aac70(int arg1)
{
  return *(unsigned char *)(arg1 + 0x48);
}

#pragma code_seg(".text$006AAEB0")
unsigned int __fastcall FUN_006aaeb0(int arg1)
{
  return *(unsigned int *)(arg1 + 0x54);
}

#pragma code_seg(".text$006AAEC0")
unsigned long long __fastcall GetSecondaryInfoField(int arg1)
{
  return *(unsigned long long *)(arg1 + 0x30);
}

#pragma code_seg(".text$006AAED0")
void __fastcall SetSecondaryInfoField(int arg1, int _edx, unsigned int arg2, unsigned int arg3)
{
  *(unsigned int *)(arg1 + 0x30) = arg2;
  *(unsigned int *)(arg1 + 0x34) = arg3;
  return;
}

#pragma code_seg(".text$006AAEF0")
unsigned long long __fastcall FUN_006aaef0(int arg1)
{
  return *(unsigned long long *)(arg1 + 0x40);
}

#pragma code_seg(".text$006AAF00")
unsigned long long __fastcall FUN_006aaf00(int arg1)
{
  return *(unsigned long long *)(arg1 + 0x48);
}

#pragma code_seg(".text$006AAF40")
unsigned char __fastcall FUN_006aaf40(int arg1)
{
  return *(unsigned char *)(arg1 + 0x5c);
}

#pragma code_seg(".text$006AC540")
unsigned int  FUN_006ac540()
{
  return 0x4c0ae114;
}

#pragma code_seg(".text$006ACEC0")
uint32_t cSC4FireProtectionSimulator::GetGZCLSID()
{
	return 0x2990c05a;
}

#pragma code_seg(".text$006ACF70")
void cSC4FireProtectionSimulator::DoDailySimulation(uint32_t date)
{
	adjustment = 1.0f;
	cSC4ProtectionSimulator::DoDailySimulation(date);
}

#pragma code_seg(".text$006ADA30")
uint32_t cSC4FireProtectionSimulator::GetFireStationCount()
{
	return stations.size();
}

#pragma code_seg(".text$006AE380")
unsigned int  FUN_006ae380()
{
  return 0xe990c045;
}
#pragma code_seg()
