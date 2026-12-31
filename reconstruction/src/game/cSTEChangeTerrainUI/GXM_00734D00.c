typedef unsigned int uint;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
int __fastcall Release_00734D00(unsigned int *param_1);
uint FUN_005e5620();
extern unsigned char PTR_FUN_00ab3868;
















/* mac: cSC4ZoneDeveloper::CreateLotToFaceRoad (mac 000e1ef4, fp) */






/* mac: cSC4ZoneDeveloper::GetLotsInCellRect (mac 000e02ca, fp) */



/* mac: cSC4ZoneDeveloper::GetLotsSurroundingRect (mac 000e0550, fp) */









/* mac: cSC4ZoneDeveloper::SimpleParcellize (mac 000e5386, fp) */






/* mac: cSC4ZoneDeveloper::Parcellize (mac 000e365a, fp) */












/* mac: cSC4ZoneDeveloper::ExistsConnectionOfType (mac 000dcd10, fp) */



/* mac: cSC4ZoneDeveloper::InitBoundaryRules (mac 000dbd5c, calls) */



/* mac: cSC4ZoneDeveloper::CanCreatePloppedLot (mac 000df35e, fp) */



/* mac: cSC4ZoneDeveloper::LayInJogStreets (mac 000e4310, fp) */



/* mac: cSC4ZoneDeveloper::ConnectRoadToAnyAdjacentStreets (mac 000ddd86, fp) */



/* mac: cSC4ZoneDeveloper::DoMessage (mac 000e2d6c, fp) */






/* mac: cSC4ZoneDeveloper::Shutdown (mac 000e0c18, fp) */












/* mac: cSC4ZoneDeveloper::Init (mac 000e100c, const) */





















/* mac: cSTEChangeTerrainUI::DoDialog (mac 004d4ab4, const) */



#pragma code_seg(".text$00734D00")
int __fastcall Release_00734D00(unsigned int *param_1)
{
  int iVar1;
  
  if (1 < (uint)param_1[2]) {
    iVar1 = param_1[2] - 1;
    param_1[2] = iVar1;
    return iVar1;
  }
  *param_1 = &PTR_FUN_00ab3868;
  FUN_005e5620(param_1);
  return 0;
}



/* mac: cSTEChangeTerrainUI::cSTEChangeTerrainUI (mac 004d49ec, fp) */


