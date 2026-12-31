typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
int __fastcall FUN_006f1040(unsigned int *param_1);
void __fastcall FUN_006f2b60(unsigned int *param_1);
unsigned int __fastcall FUN_006f35b0(unsigned int self, int _edx, byte param_2);
uint FUN_005e5620();
extern unsigned char PTR_FUN_00ab2998;
extern unsigned char PTR_FUN_00ab29b0;

/* mac: __ZThn4_N19cSC4WealthRequester14QueryInterfaceEmPPv (mac 006444b8, fp) */



/* mac: cSC4WealthRequester::cSC4WealthRequester (mac 000d72e6, fp) */
#pragma code_seg(".text$006F1040")
int __fastcall FUN_006f1040(unsigned int *param_1)
{
  int iVar1;
  
  if (1 < (uint)param_1[2]) {
    iVar1 = param_1[2] - 1;
    param_1[2] = iVar1;
    return iVar1;
  }
  *param_1 = &PTR_FUN_00ab29b0;
  param_1[1] = &PTR_FUN_00ab2998;
  FUN_005e5620(param_1);
  return 0;
}












/* mac: cSC4PropDeveloper::HandleRemoveNetworkOccupant (mac 000d66a8, fp) */















/* mac: cSC4PropDeveloper::Init (mac 000d7344, string) */


















/* mac: cSC4PropDeveloper::UpdateLotStateProps (mac 000d69dc, const) */












/* mac: cSC4PropDeveloper::Shutdown (mac 000d8da6, fp) */



/* mac: cSC4PropDeveloper::HandleRemoveOccupant (mac 000d6f5c, fp) */






/* mac: cSC4PropDeveloper::cSC4PropDeveloper (mac 000d8682, fp) */



#pragma code_seg(".text$006F35B0")
unsigned int __fastcall FUN_006f35b0(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_006f2b60)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



/* mac: std::list<cISC4PropOccupant*,std::allocator<cISC4PropOccupant*>>::push_back (mac 006455d8, fp) */






/* mac: cSC4PropDeveloper::Read (mac 000d885e, fp) */



/* mac: cSC4FireProtectionSimulator::ProtectionGetDispatchType (mac 00236d2c, vtable) */



/* mac: cSC4ProtectionSimulator::ReturnDispatchToStation (mac 0007c8e6, fp) */



/* mac: cSC4ProtectionSimulator::Read (mac 0007ceb0, fp) */



/* mac: cSC4ProtectionSimulator::DoDispatchEnd (mac 0007c9ac, fp) */



/* mac: cSC4ProtectionSimulator::UpdateUnadjustedProtectionGrid (mac 0007c4b2, calls) */



/* mac: cSC4ProtectionSimulator::UpdateBothGridsByPosition (mac 0007c77a, calls) */


