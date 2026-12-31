typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void __fastcall FUN_0080e1d0(unsigned int *param_1);
unsigned int __fastcall FUN_0080e740(unsigned int self, int _edx, byte param_2);
uint FUN_005e5620();

/* mac: cSC4OrdinanceSimulator::SetOrdinanceAvailable (mac 00531c9a, const) */



/* mac: cSC4OrdinanceSimulator::SetOrdinanceOn (mac 00531a10, fp) */



/* mac: cSC4OrdinanceSimulator::SimulationBegin (mac 0053225c, calls) */



/* mac: cSC4OrdinanceSimulator::DoMonthlySimulation (mac 00532346, const) */



/* mac: cSC4OrdinanceSimulator::DoMessage (mac 00532504, fp) */
























/* mac: cSC4OrdinanceSimulator::CreateStandardOrdinance (mac 0053272a, calls) */



/* mac: cSC4OrdinanceSimulator::LoadAllStandardOrdinances (mac 00531774, fp) */









#pragma code_seg(".text$0080E740")
unsigned int __fastcall FUN_0080e740(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_0080e1d0)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



/* mac: cSC4OrdinanceSimulator::Init (mac 005317ce, string) */




































































