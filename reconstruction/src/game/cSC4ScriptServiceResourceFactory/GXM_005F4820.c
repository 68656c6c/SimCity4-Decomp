typedef unsigned int uint; typedef unsigned char byte;
typedef long long longlong;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
unsigned int * __fastcall FUN_005f4820(unsigned int *self, int _edx, byte param_2);
void __fastcall SetDynamic_005F8170(int self, int _edx, char param_2);
uint FUN_005e5620();
uint FUN_005f7c80();
extern unsigned char PTR_FUN_00aa51d8;

























/* mac: cSC4ResponseCurve::SetResponseCurveData (mac 0007de4a, fp) */



/* mac: cSC4ScriptServiceResourceFactory::QueryInterface (mac 0024077a, const) */



/* mac: cSC4ScriptServiceResourceFactory::~cSC4ScriptServiceResourceFactory (mac 00240756, vtable) */
#pragma code_seg(".text$005F4820")
unsigned int * __fastcall FUN_005f4820(unsigned int *self, int _edx, byte param_2)
{
  *self = &PTR_FUN_00aa51d8;
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



/* mac: cSC4ScriptServiceResourceFactory::cSC4ScriptServiceResourceFactory (mac 002408ee, calls) */



/* mac: cSC4SignpostOccupant::SetAllFlags (mac 004c545a, fp) */



/* mac: cSC4SignpostOccupant::SetDynamic (mac 004c551a, fp) */



























/* mac: cSC4SignpostOccupant::LoadTextures (mac 004c5b20, const) */



/* mac: cSC4SignpostOccupant::RebuildModel (mac 004c5ddc, calls) */



/* mac: cSC4SignpostOccupant::Init (mac 004c6ed8, fp) */



/* mac: cSC4TextDecalOccupant::SetPosition (mac 004c7c56, fp) */









/* mac: cSC4TextDecalOccupant::Init (mac 004c7cea, fp) */



/* mac: cSC4TextDecalOccupant::DoMessage (mac 004c7aec, fp) */



/* mac: cSC4TextDecalOccupant::SetDynamic (mac 004c7778, fp) */
#pragma code_seg(".text$005F8170")
void __fastcall SetDynamic_005F8170(int self, int _edx, char param_2)
{
  if (*(char *)(self + 0x8c) != param_2) {
    *(char *)(self + 0x8c) = param_2;
    FUN_005f7c80();
  }
  return;
}



/* mac: cSC4TextDecalOccupant::UpdateTexture (mac 004c779a, const) */



/* mac: cSC4TextDecalOccupant::SetAllFlags (mac 004c7a2a, fp) */



/* mac: cSC4TextDecalOccupant::SetText (mac 004c7822, fp) */


