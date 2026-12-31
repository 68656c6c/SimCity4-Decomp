typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void __fastcall FUN_007a0280(unsigned int *param_1);
unsigned int __fastcall FUN_007a0480(unsigned int self, int _edx, byte param_2);
unsigned int __fastcall FUN_007a0f10(unsigned int self, int _edx, byte param_2);
uint FUN_005e5620();
uint FUN_007a04a0();







/* mac: cSC4WinIntroVideoScreen::cSC4WinIntroVideoScreen (mac 001ce900, fp) */



/* mac: cSC4WinIntroVideoScreen::QueryInterface (mac 001ce9ac, vtable) */



/* mac: cSC4WinIntroVideoScreen::DoMessage (mac 001cef7c, const) */



/* mac: cSC4WinIntroVideoScreen::GZOnKeyDown (mac 001cf154, vtable) */



/* mac: cSC4WinIntroVideoScreen::GZPaint (mac 001cf186, vtable) */



/* mac: cSC4WinIntroVideoScreen::~cSC4WinIntroVideoScreen (mac 001cecc8, vtable) */



/* mac: cSC4WinLoadHeightField::GetSelection (mac 002e824e, calls) */



/* mac: cSC4WinLoadHeightField::~cSC4WinLoadHeightField (mac 002e80de, vtable) */



/* mac: cSC4WinLoadHeightField::Init (mac 002e827a, const) */



/* mac: cSC4WinMapView::QueryInterface (mac 0027984a, fp) */









/* mac: cSC4WinMapView::Init (mac 0027a904, fp) */



/* mac: SC4DoButtonExclusion (mac 00280cc8, calls) */



/* mac: EnableChildWinSequence (mac 002798bc, fp) */





















/* mac: cSC4WinMapView::Shutdown (mac 0027c26e, fp) */



/* mac: cSC4ComplexViewOccupantFilter::cSC4ComplexViewOccupantFilter (mac 0027fbf8, fp) */





















#pragma code_seg(".text$007A0480")
unsigned int __fastcall FUN_007a0480(unsigned int self, int _edx, byte param_2)
{
  FUN_007a04a0();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



/* mac: cSC4WinMapView::DisplayLegend (mac 0027aabe, const) */



/* mac: cSC4WinMapView::AddNewHighlight (mac 0027ba5c, fp) */









#pragma code_seg(".text$007A0F10")
unsigned int __fastcall FUN_007a0f10(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_007a0280)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}


