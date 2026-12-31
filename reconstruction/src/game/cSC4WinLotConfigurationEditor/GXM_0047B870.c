typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
unsigned int * __fastcall FUN_0047b870(unsigned int *self, int _edx, byte param_2);
void  FUN_0047e530(int param_1, int param_2, unsigned int param_3);
uint FUN_0047b810();
uint FUN_0047d870();
uint FUN_005e5620();
extern unsigned char PTR_FUN_00a8738c;

/* mac: cGZWin::ChildMoveRelative (mac 0010cde6, vtable) */












/* mac: cGZWinGen::GetGutters (mac 001b22d8, vtable) */



/* mac: cSC4WinLotConfigurationEditor::GetIdentityInfoForLotConfigurationExemplarKey (mac 003183e0, calls) */



/* mac: cSC4WinLotConfigurationEditor::GoTo3DView (mac 00317d3c, fp) */



#pragma code_seg(".text$0047B870")
unsigned int * __fastcall FUN_0047b870(unsigned int *self, int _edx, byte param_2)
{
  *self = &PTR_FUN_00a8738c;
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



/* mac: cSC4WinLotConfigurationEditor::PostInit (mac 00318844, const) */



/* mac: cSC4WinLotConfigurationEditor::GetIdentityInfoForLotConfigurationType (mac 003184b4, calls) */



/* mac: cSC4WinLotConfigurationEditor::Prepare3DView (mac 00318b7e, calls) */



/* mac: cSC4WinLotConfigurationEditor::Refresh3DView (mac 003191fc, vtable) */






/* mac: cGZWin::GetChildAs (mac 0010aea6, vtable) */









/* mac: cSC4WinLotConfigurationEditor::DoShowHelpUI (mac 0031736c, string) */



/* mac: cSC4WinLotConfigurationEditor::DoSelectTexturesUI (mac 0031e3e8, const) */



/* mac: cSC4WinLotConfigurationEditor::MessageBoxA (mac 00317bc4, fp) */



/* mac: cSC4WinLotConfigurationEditor::VerifyObjectsAreWithinLotBounds (mac 00317c4e, string) */






/* mac: cSC4LotConfigurationIdentityInfo::cSC4LotConfigurationIdentityInfo (mac 0070ee02, fp) */



/* mac: cSC4WinLotConfigurationChooser::RemoveLotConfigurationTypeFromGrid (mac 00317aee, fp) */



/* mac: cSC4WinLotConfigurationEditor::cSC4WinLotConfigurationEditor (mac 003274f2, fp) */






/* mac: cSC4WinLotConfigurationEditor::DoSet3DViewSlopeUI (mac 00318f36, fp) */



/* mac: cSC4WinLotConfigurationEditor::TriggerLotConfigurationRedraw (mac 00322202, calls) */



#pragma code_seg(".text$0047E530")
void  FUN_0047e530(int param_1, int param_2, unsigned int param_3)
{
  if (0x40 < (int)(param_2 - param_1 & 0xfffffffcU)) {
    FUN_0047d870(param_1,param_1 + 0x40,param_3);
    FUN_0047b810(param_1 + 0x40,param_2,0,param_3);
    return;
  }
  FUN_0047d870(param_1,param_2,param_3);
  return;
}



/* mac: cSC4WinLotConfigurationChooser::GetSelectedLotConfigurationKey (mac 003183b6, calls) */






/* mac: cSC4WinLotConfigurationEditor::DoSetNetworkNodePathUI (mac 0031e7a4, fp) */















/* mac: std::sort<__gnu_cxx::__normal_iterator<unsigned_long*,std::vector<unsigned_long,std::allocator<unsigned_long>>>> (mac 006e2006, fp) */


