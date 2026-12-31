typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
unsigned int __fastcall Shutdown_0057F920(int *param_1);
unsigned int * __fastcall FUN_0057ff20(unsigned int *self, int _edx, byte param_2);
uint FUN_005e5620();
extern unsigned char PTR_FUN_00a9ea2c;
extern unsigned char PTR_FUN_00a9ea3c;
extern unsigned char PTR_FUN_00a9ea60;







/* mac: cSC4DisasterManagerVolcano::GetLavaHeightByCityCell (mac 003429ec, vtable) */






/* mac: cSC4DisasterInstanceVolcano::SetLocation (mac 003426a6, fp) */



/* mac: cSC4DisasterInstanceVolcano::SetState (mac 003434be, fp) */



/* mac: cSC4DisasterInstanceVolcano::Shutdown (mac 00342b7a, fp) */



/* mac: cSC4DisasterInstanceVolcano::cSC4DisasterInstanceVolcano (mac 0034339e, fp) */



/* mac: cSC4DisasterInstanceVolcano::DoAnimationTick (mac 00343140, fp) */















#pragma code_seg(".text$0057FF20")
unsigned int * __fastcall FUN_0057ff20(unsigned int *self, int _edx, byte param_2)
{
  *self = &PTR_FUN_00a9ea60;
  self[1] = &PTR_FUN_00a9ea3c;
  self[2] = &PTR_FUN_00a9ea2c;
  if (*(char *)(self + 8) != '\0') {
    ((uint (__fastcall*)())Shutdown_0057F920)();
  }
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



/* mac: cSC4DisasterInstanceVolcano::Init (mac 00342e8e, fp) */



/* mac: cSC4ViewInputControlEffectDisaster::cSC4ViewInputControlEffectDisaster (mac 002d404c, const) */



/* mac: cSC4ViewInputControl::FinalRelease (mac 0007bb06, vtable) */



/* mac: cSC4ViewInputControlEffectDisaster::~cSC4ViewInputControlEffectDisaster (mac 002d410a, vtable) */



/* mac: cSC4ViewInputControlTorch::SendTorchToolAudioMessage (mac 002b71ae, fp) */



/* mac: cSC4ViewInputControlTorch::cSC4ViewInputControlTorch (mac 002b7116, fp) */



/* mac: cSC4ViewInputControlTorch::Init (mac 002b771a, const) */



/* mac: cSC4ViewInputControlTorch::ActivateTorch (mac 002b72f2, fp) */



/* mac: cSC4ViewInputControlTorch::ShutdownTorchEffect (mac 002b7266, fp) */



/* mac: cSC4ViewInputControlTorch::Shutdown (mac 002b7684, fp) */



/* mac: cSC4ViewInputControlTorch::OnMouseDownL (mac 002b7554, const) */



/* mac: cSC4ViewInputControlTorch::OnMouseUpL (mac 002b74d0, fp) */



/* mac: cSC4ViewInputControlTorch::OnMouseMove (mac 002b73ea, fp) */


















/* mac: cSC4AttractorDescription::cSC4AttractorDescription (mac 003e1dfe, calls) */












/* mac: operator>> (mac 00761a94, calls) */


