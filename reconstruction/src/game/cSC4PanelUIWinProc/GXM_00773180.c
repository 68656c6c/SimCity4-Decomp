typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void __fastcall FUN_00773100(unsigned int *param_1);
unsigned int __fastcall FUN_00773180(unsigned int self, int _edx, byte param_2);
unsigned int * __fastcall FUN_00774450(unsigned int *self, int _edx, byte param_2);
void __fastcall FUN_00776600(unsigned int *param_1);
unsigned int __fastcall FUN_00776680(unsigned int self, int _edx, byte param_2);
void __fastcall FUN_00777800(unsigned int *param_1);
unsigned int __fastcall FUN_00777b90(unsigned int self, int _edx, byte param_2);
uint FUN_005e5620();
extern unsigned char PTR_FUN_00ab51e4;




/* mac: cSC4NewsTickerWinProc::DoMessage (mac 00254148, fp) */









/* mac: cSC4NewsTickerWinProc::cSC4NewsTickerWinProc (mac 00253c54, fp) */






#pragma code_seg(".text$00773180")
unsigned int __fastcall FUN_00773180(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_00773100)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



/* mac: cSC4NewsTickerWinProc::updateBodyTextCtrl (mac 002534bc, fp) */



/* mac: cSC4NewsTickerWinProc::DisplayNewsFlipperLine (mac 00252c4c, fp) */



/* mac: cSC4NewsTickerWinProc::DoFlipperMessage (mac 002544f8, fp) */



/* mac: cSC4PanelUIWinProc::~cSC4PanelUIWinProc (mac 002849ba, vtable) */
#pragma code_seg(".text$00774450")
unsigned int * __fastcall FUN_00774450(unsigned int *self, int _edx, byte param_2)
{
  *self = &PTR_FUN_00ab51e4;
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}






/* mac: cSC4PickSimWinProc::SetScrollButtons (mac 00281f1c, const) */



/* mac: cSC4PickSimWinProc::ValidateText (mac 00281dfc, fp) */



/* mac: cSC4PickSimWinProc::~cSC4PickSimWinProc (mac 00282ab2, vtable) */






/* mac: cSC4PickSimWinProc::SetupPickSims (mac 00282c3c, const) */



/* mac: cSC4PickSimWinProc::SortByName (mac 00282ed2, fp) */



/* mac: cSC4PickSimWinProc::MoveIn (mac 0028313e, fp) */



/* mac: cSC4PickSimWinProc::PickHead (mac 002833fa, const) */



/* mac: std::string::replace (mac 00c73d41, calls) */



/* mac: SC4InsertNumberIntoString (mac 00281c60, fp) */



/* mac: cSC4PickSimWinProc::cSC4PickSimWinProc (mac 002829d8, fp) */






#pragma code_seg(".text$00776680")
unsigned int __fastcall FUN_00776680(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_00776600)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



/* mac: cSC4PickSimWinProc::Shutdown (mac 00282b5e, calls) */



/* mac: cSC4PickSimWinProc::DoWinProcMessage (mac 002838c8, const) */









/* mac: cSC4ProgressScreen::cSC4ProgressScreen (mac 0025e62a, fp) */






/* mac: cSC4ProgressScreen::DoMessage (mac 0025e01a, fp) */



/* mac: cSC4ProgressScreen::RepaintForObliterationProgress (mac 0025d574, const) */






/* mac: cSC4ProgressScreen::Init (mac 0025e2b4, const) */



#pragma code_seg(".text$00777B90")
unsigned int __fastcall FUN_00777b90(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_00777800)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}











