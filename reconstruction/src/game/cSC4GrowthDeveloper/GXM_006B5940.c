typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void  FUN_006b5730(unsigned int *param_1, unsigned int *param_2, unsigned int param_3);
void  FUN_006b5940(int param_1, int param_2, unsigned int param_3);
void __fastcall FUN_006b7640(unsigned int *param_1);
unsigned int __fastcall FUN_006b7890(unsigned int self, int _edx, byte param_2);
unsigned int * __fastcall FUN_006b8a40(unsigned int *self, int _edx, byte param_2);
uint FUN_005e5620();
uint FUN_006b4a50();
extern unsigned char PTR_FUN_00ab1508;
extern unsigned char PTR_FUN_00ab1520;
extern unsigned char PTR_FUN_00ab1530;






















#pragma code_seg(".text$006B5940")
void  FUN_006b5940(int param_1, int param_2, unsigned int param_3)
{
  if (0x10 < (param_2 - param_1) / 0xc) {
    ((uint (*)())FUN_006b5730)(param_1,param_1 + 0xc0,param_3);
    FUN_006b4a50(param_1 + 0xc0,param_2,0,param_3);
    return;
  }
  ((uint (*)())FUN_006b5730)(param_1,param_2,param_3);
  return;
}















/* mac: cSC4GrowthDeveloper::GetAbandonmentThreshold (mac 0065cfb4, vtable) */












/* mac: cSC4GrowthDeveloper::~cSC4GrowthDeveloper (mac 000fe1ec, vtable) */
#pragma code_seg(".text$006B7890")
unsigned int __fastcall FUN_006b7890(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_006b7640)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



/* mac: cSC4GrowthDeveloper::Init (mac 000ff4ba, string) */



#pragma code_seg(".text$006B8A40")
unsigned int * __fastcall FUN_006b8a40(unsigned int *self, int _edx, byte param_2)
{
  *self = &PTR_FUN_00ab1530;
  self[1] = &PTR_FUN_00ab1520;
  self[2] = &PTR_FUN_00ab1508;
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



/* mac: cSC4GrowthDeveloper::GetGZCLSID (mac 0065ae70, vtable) */









/* mac: cSC4LandfillDeveloper::RecordHistoryData (mac 000405b6, fp) */






/* mac: cSC4LandfillDeveloper::UpdateBudgetRequirements (mac 000406a8, fp) */



/* mac: cSC4LandfillDeveloper::DoMonthlySimulation (mac 000414b6, const) */



/* mac: cSC4LandfillDeveloper::DezoneArea (mac 00040324, fp) */



/* mac: std::remove<std::_List_iterator<cSC4LandfillZone*>,cSC4LandfillZone*> (mac 006057a2, fp) */



/* mac: cSC4LandfillDeveloper::Shutdown (mac 000411de, fp) */



/* mac: cSC4LandfillDeveloper::RemoveZone (mac 00040bd8, fp) */



/* mac: cSC4LandfillDeveloper::HandleZoneOverlap (mac 00040c96, fp) */












/* mac: cSC4LandfillDeveloper::DoTerrainChanged (mac 0004105c, fp) */



/* mac: cSC4LandfillDeveloper::DoZoneChange (mac 00040dc4, fp) */


