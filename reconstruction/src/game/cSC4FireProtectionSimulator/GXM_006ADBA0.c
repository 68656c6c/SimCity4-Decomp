typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void __fastcall FUN_006adb20(unsigned int *param_1);
unsigned int __fastcall FUN_006adba0(unsigned int self, int _edx, byte param_2);
void __fastcall FUN_006aeaf0(unsigned int *param_1);
unsigned int __fastcall FUN_006aed20(unsigned int self, int _edx, byte param_2);
uint FUN_005e5620();










/* mac: cSC4FirePlaneDispatchSource::cSC4FirePlaneDispatchSource (mac 004d282c, fp) */












/* mac: cSC4FireProtectionSimulator::ProtectionGetStationFunding (mac 00236d36, vtable) */



/* mac: cSC4FireProtectionSimulator::BeginStrike (mac 00236b02, fp) */



/* mac: cSC4FireProtectionSimulator::Shutdown (mac 002370d6, fp) */



/* mac: cSC4FireProtectionSimulator::Read (mac 002368d0, fp) */



/* mac: cSC4FireProtectionSimulator::ProtectionEndOfCycle (mac 00236f5c, const) */






/* mac: cSC4FireProtectionSimulator::ProtectionGetDispatchEffect (mac 00237280, const) */



/* mac: cSC4FireProtectionSimulator::ProtectionGetStationEffect (mac 00236dac, const) */



/* mac: cSC4FireProtectionSimulator::cSC4FireProtectionSimulator (mac 00238010, fp) */









#pragma code_seg(".text$006ADBA0")
unsigned int __fastcall FUN_006adba0(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_006adb20)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



/* mac: cSC4FireProtectionSimulator::ReadSimulatorTunableValues (mac 00237b58, const) */






/* mac: cSC4FireProtectionSimulator::Init (mac 00237e72, const) */






/* mac: cSC4FlammabilitySimulator::Read (mac 0008e354, fp) */












/* mac: cSC4FlammabilitySimulator::ReadSimulatorTunableValues (mac 0008ddd2, const) */



#pragma code_seg(".text$006AED20")
unsigned int __fastcall FUN_006aed20(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_006aeaf0)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



/* mac: cSC4FlammabilitySimulator::Shutdown (mac 0008e02e, fp) */



/* mac: cSC4FlammabilitySimulator::ComputeTractRawFlammability (mac 0008ed2a, fp) */






/* mac: cSC4FlammabilitySimulator::DoOccupantUpdate (mac 0008ef1a, calls) */



/* mac: cSC4FlammabilitySimulator::Init (mac 0008f2ac, string) */



/* mac: cSC4FlammabilitySimulator::EndOfCycle (mac 0008ea7a, const) */



/* mac: cSC4FlammabilitySimulator::DoDailySimulation (mac 0008eb68, fp) */



/* mac: cSC4FlammabilitySimulator::DoMessage (mac 0008f130, fp) */





