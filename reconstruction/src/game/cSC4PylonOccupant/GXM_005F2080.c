typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void __fastcall FUN_005f1c50(unsigned int *param_1);
unsigned int __fastcall FUN_005f2080(unsigned int self, int _edx, byte param_2);
uint FUN_005e5620();




/* mac: cSC4PropOccupantAutomataController::cSC4PropOccupantAutomataController (mac 00105c9c, fp) */






/* mac: cSC4PropOccupantAutomataController::Init (mac 001041ba, fp) */






/* mac: cSC4PropOccupantVisualEffect::cSC4PropOccupantVisualEffect (mac 00105f78, fp) */






/* mac: cSC4PropOccupantVisualEffect::Write (mac 0010516e, fp) */






/* mac: cSC4PylonOccupant::QueryInterface (mac 00198f00, fp) */



/* mac: cSC4PylonOccupant::Init (mac 00199cfc, fp) */



/* mac: cSC4PylonOccupant::Read (mac 00199a42, fp) */



/* mac: cSC4PylonOccupant::PlaceInOccupantManager (mac 0019932c, fp) */



/* mac: cSC4PylonOccupant::PlaceInRenderer (mac 00199402, calls) */



/* mac: cSC4PylonOccupant::BuildMySimTexture (mac 00199ebe, fp) */












#pragma code_seg(".text$005F2080")
unsigned int __fastcall FUN_005f2080(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_005f1c50)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



/* mac: cSC4PylonOccupant::RebuildModel (mac 0019a392, const) */



/* mac: cSC4PylonOccupant::SetPosition (mac 0019a77a, fp) */



/* mac: cSC4PylonOccupant::DoMessage (mac 0019a9fa, fp) */



/* mac: cSC4PylonOccupant::Draw (mac 0019a800, fp) */












































