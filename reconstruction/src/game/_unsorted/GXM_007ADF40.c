typedef unsigned int uint;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void  FUN_007ac490(unsigned int *param_1, unsigned int *param_2, unsigned int param_3, unsigned int param_4);
void  FUN_007add30(unsigned int *param_1, unsigned int *param_2, unsigned int param_3);
void  FUN_007adf40(int param_1, int param_2, unsigned int param_3);




/* mac: cSC4WinRegionScreen::ShowPanel (mac 001a2252, fp) */



/* mac: cSC4WinRegionScreen::ReadTunableValues (mac 0019fbde, const) */



/* mac: cSC4WinRegionScreen::SetUserPreferencesToCurrentRegion (mac 0019f21e, fp) */



/* mac: cSC4WinRegionScreen::SetUserPreferencesToCurrentPosition (mac 0019f298, fp) */



/* mac: cSC4WinRegionScreen::ShutdownApplicationServices (mac 0019ef66, fp) */









/* mac: cSC4WinRegionScroll::~cSC4WinRegionScroll (mac 0019ed9e, vtable) */



/* mac: cSC4WinRegionScroll::SetMouseScroll (mac 001a0882, fp) */



/* mac: cSC4RegionalTerrainView::cSC4RegionalTerrainView (mac 001a0ff4, fp) */



/* mac: cSC4WinRegionScreen::GZPaint (mac 001a0be4, vtable) */





















/* mac: cSC4WinRegionScreen::LoadRegion (mac 001a0eb4, fp) */



/* mac: cSC4WinRegionScreen::LaunchRegionalCity (mac 001a1808, calls) */












#pragma code_seg(".text$007ADF40")
void  FUN_007adf40(int param_1, int param_2, unsigned int param_3)
{
  if (0x10 < (param_2 - param_1) / 0xc) {
    ((uint (*)())FUN_007add30)(param_1,param_1 + 0xc0,param_3);
    ((uint (*)())FUN_007ac490)(param_1 + 0xc0,param_2,0,param_3);
    return;
  }
  ((uint (*)())FUN_007add30)(param_1,param_2,param_3);
  return;
}





















/* mac: std::vector<cSC4RegionViewCity,std::allocator<cSC4RegionViewCity>>::erase (mac 006a8466, fp) */



/* mac: cSC4WinRegionScreen::GetOrCreateRegionalCity (mac 0019f368, string) */



/* mac: cSC4WinRegionScreen::UpdatePopulation (mac 0019f7e4, fp) */









/* mac: cSC4WinRegionScreen::LaunchCity (mac 001a190e, fp) */


