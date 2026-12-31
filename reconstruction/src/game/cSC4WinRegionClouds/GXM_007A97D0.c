typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
uint __fastcall FUN_007a93e0(int param_1);
void __fastcall FUN_007a97d0(int self, int _edx, int param_2, int param_3);
void __fastcall FUN_007a9b90(unsigned int *param_1);
unsigned int __fastcall FUN_007a9c00(unsigned int self, int _edx, byte param_2);
unsigned int __fastcall FUN_007ab5c0(unsigned int self, int _edx, byte param_2);
void __fastcall FUN_007ab5e0(unsigned int *param_1);
uint FUN_005e5620();

/* mac: cSC4WinMiniMap::SetArea (mac 004006a6, fp) */












/* mac: cGZWin::create_private_buffer (mac 0010b3fe, vtable) */





















#pragma code_seg(".text$007A97D0")
void __fastcall FUN_007a97d0(int self, int _edx, int param_2, int param_3)
{
  int iVar1;
  unsigned int *puVar2;
  
  iVar1 = 0;
  if (0 < param_3) {
    puVar2 = (unsigned int *)(self + 0xe0);
    do {
      *puVar2 = *(unsigned int *)(param_2 + iVar1 * 4);
      iVar1 = iVar1 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar1 < param_3);
  }
  *(int *)(self + 0x120) = param_3;
  ((uint (__fastcall*)())FUN_007a93e0)();
  return;
}



/* mac: cSC4WinMiniMap::SetFlags (mac 003fe324, vtable) */



/* mac: cSC4WinRegionClouds::SetDriftVector (mac 002cd70e, fp) */



/* mac: cSC4WinRegionClouds::Init (mac 002cd878, const) */



/* mac: cSC4WinRegionClouds::cSC4WinRegionClouds (mac 002cdfaa, fp) */






/* mac: cSC4WinRegionClouds::~cSC4WinRegionClouds (mac 002ce0f0, vtable) */
#pragma code_seg(".text$007A9C00")
unsigned int __fastcall FUN_007a9c00(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_007a9b90)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



/* mac: cSC4WinRegionClouds::SetCloudArea (mac 002cddb4, fp) */



/* mac: cSC4WinRegionClouds::GZPaint (mac 002cd9e0, vtable) */









/* mac: cSC4WinRegionScreen::QueryInterface (mac 0019ef02, vtable) */















/* mac: cSC4RegionalTerrainMap::cSC4RegionalTerrainMap (mac 001a0f94, const) */






/* mac: cSC4WinRegionScroll::cSC4WinRegionScroll (mac 0019f560, fp) */



/* mac: cSC4WinRegionScroll::GZOnMouseMove (mac 0019f91c, vtable) */



/* mac: cSC4WinRegionScroll::GZPaint (mac 0019ffc6, fp) */






#pragma code_seg(".text$007AB5C0")
unsigned int __fastcall FUN_007ab5c0(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_007ab5e0)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}









/* mac: cSC4RegionalTerrainView::Update (mac 001a0756, fp) */



/* mac: cSC4WinRegionScreen::GZOnMouseMove (mac 0019f0c4, vtable) */



/* mac: cSC4WinRegionScreen::PostRegionScreenMessage (mac 001a10b8, fp) */


