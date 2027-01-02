#include "cSC4PoliceHelicopterDispatchSource.h"
#include "cSC4PoliceSimulator.h"

typedef unsigned char byte;
unsigned int __fastcall FUN_006dc9c0(unsigned int arg1, int _edx, byte arg2);
unsigned int  FUN_006e0050();
unsigned char __fastcall FUN_006e0120(int arg1);
unsigned int __fastcall FUN_006e0130(int arg1);
double __fastcall FUN_006e0200(int arg1);
int FUN_006dc730(...);
extern bool gIsShutdownRegistered_00B49B60;

#pragma code_seg(".text$006DC9C0")
unsigned int __fastcall FUN_006dc9c0(unsigned int arg1, int _edx, byte arg2)
{
  FUN_006dc730();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}

#pragma code_seg(".text$006DF750")
uint32_t cSC4PoliceHelicopterDispatchSource::GetGZCLSID()
{
	return 0xc0b06e8;
}

#pragma code_seg(".text$006E0050")
unsigned int  FUN_006e0050()
{
  return 0x6990c04f;
}

#pragma code_seg(".text$006E0100")
bool cSC4PoliceSimulator::StaticShutdown(void *)
{
	if (gIsShutdownRegistered_00B49B60)
		gIsShutdownRegistered_00B49B60 = false;
	return true;
}

#pragma code_seg(".text$006E0120")
unsigned char __fastcall FUN_006e0120(int arg1)
{
  return *(unsigned char *)(arg1 + 0xa4);
}

#pragma code_seg(".text$006E0130")
unsigned int __fastcall FUN_006e0130(int arg1)
{
  return *(unsigned int *)(arg1 + 0xa8);
}

#pragma code_seg(".text$006E0200")
double __fastcall FUN_006e0200(int arg1)
{
  return (double)*(float *)(arg1 + 0x98);
}
#pragma code_seg()
