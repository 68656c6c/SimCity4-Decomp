typedef unsigned int uint;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
unsigned int * __fastcall FUN_004bb900(unsigned int *self, int _edx, unsigned int param_2);
unsigned int * __fastcall FUN_004bdc60(unsigned int *param_1);
unsigned int * __fastcall FUN_004bdf70(unsigned int *param_1);
uint FUN_005ea080();
uint FUN_005fb320();
extern unsigned char PTR_FUN_00a903b8;
extern unsigned char PTR_FUN_00a905c0;
extern unsigned char PTR_FUN_00a9068c;
extern unsigned char PTR_FUN_00a906a4;




/* mac: cSC4ViewInputControlEffect::PlayTriggerEffect (mac 002b67b8, calls) */



/* mac: cSC4ViewInputControlEffect::OnMouseDownL (mac 002b68a8, fp) */






/* mac: cSC4ViewInputControlFlora::cSC4ViewInputControlFlora (mac 002d0018, fp) */
#pragma code_seg(".text$004BB900")
unsigned int * __fastcall FUN_004bb900(unsigned int *self, int _edx, unsigned int param_2)
{
  FUN_005fb320();
  self[10] = param_2;
  self[0xb] = 0;
  *(unsigned char *)(self + 0xc) = 0;
  *(unsigned char *)((int)self + 0x31) = 0;
  self[0xe] = 0;
  self[0xf] = 0;
  self[0x10] = 0;
  self[0x11] = 0;
  *(unsigned char *)(self + 0x12) = 0;
  *self = &PTR_FUN_00a903b8;
  return self;
}



/* mac: cSC4ViewInputControlFlora::Shutdown (mac 002d00fe, vtable) */



/* mac: cSC4ViewInputControlFlora::Init (mac 002d006c, const) */



/* mac: _IsWaterTerrain (mac 002d0174, calls) */



/* mac: cSC4ViewInputControlFlora::OnMouseDownL (mac 002d0576, vtable) */



/* mac: cSC4ViewInputControlFlora::OnMouseMove (mac 002d024c, vtable) */






/* mac: cSC4ViewInputControlGameOfLife::Shutdown (mac 00238660, const) */



/* mac: cSC4GameOfLifeSimulator::Init (mac 002385e6, fp) */



/* mac: cSC4ViewInputControlGameOfLife::Update (mac 00238540, fp) */



/* mac: cSC4ViewInputControlGameOfLife::cSC4ViewInputControlGameOfLife (mac 00238b88, const) */









/* mac: cSC4ViewInputControlGameOfLife::Init (mac 0023882a, const) */






/* mac: cSC4ViewInputControlGameOfLife::OnMouseDownL (mac 00238a0c, fp) */






/* mac: cSC4ViewInputControlLabelTool::Init (mac 0049110c, const) */






/* mac: cSC4ViewInputControlLabelTool::DoMessage (mac 00491154, const) */



/* mac: cSC4ViewInputControlLabelTool::FindAvenueCenterAndOrientation (mac 004913f0, fp) */



/* mac: cSC4ViewInputControlLabelTool::cSC4ViewInputControlLabelTool (mac 00491d78, fp) */



/* mac: cSC4ViewInputControlCitySituations::Shutdown (mac 00490d3e, fp) */



/* mac: cSC4ViewInputControlLabelTool::UpdateTextDecal (mac 00491972, const) */









/* mac: cSC4ViewInputControlLabelTool::DoEditLabelUI (mac 00491b3e, const) */



/* mac: cSC4ViewInputControlLabelTool::OnMouseDownL (mac 00491edc, fp) */



/* mac: cSC4ViewInputControlLabelTool::OnMouseUpL (mac 0049212a, fp) */



/* mac: cSC4ViewInputControlLevelTerrain::Shutdown (mac 002d09da, fp) */



/* mac: cSC4ViewInputControlLevelTerrain::cSC4ViewInputControlLevelTerrain (mac 002d0a46, const) */
#pragma code_seg(".text$004BDC60")
unsigned int * __fastcall FUN_004bdc60(unsigned int *param_1)
{
  FUN_005fb320();
  param_1[10] = 0;
  param_1[0xb] = 0;
  *(unsigned char *)(param_1 + 0xc) = 0;
  *param_1 = &PTR_FUN_00a905c0;
  param_1[3] = 0x88cea620;
  param_1[4] = 0x71e5703;
  return param_1;
}



/* mac: cSC4ViewInputControlLevelTerrain::Init (mac 002d08b6, fp) */



/* mac: cSC4ViewInputControlLevelTerrain::OnMouseUpL (mac 002d0a84, fp) */






/* mac: cSC4PlaceLotOccupantFilter::cSC4PlaceLotOccupantFilter (mac 006f874a, fp) */
#pragma code_seg(".text$004BDF70")
unsigned int * __fastcall FUN_004bdf70(unsigned int *param_1)
{
  FUN_005ea080();
  *param_1 = &PTR_FUN_00a906a4;
  param_1[1] = &PTR_FUN_00a9068c;
  return param_1;
}


