#include "cSC4View3DWin.h"

#pragma code_seg(".text$007E56F0")
cIGZWinKeyAccelerator *cSC4View3DWin::GetKeyAccelerator()
{
  return viewKeyAccelerator;
}

#pragma code_seg(".text$007E57E0")
void cSC4View3DWin::GetCurrentViewLevelInfo(cSC4ViewLevelInformation &info)
{
  info.level = currentViewLevel;
}

#pragma code_seg(".text$007E57F0")
int32_t cSC4View3DWin::GetCurrentViewLevel()
{
  return currentViewLevel;
}

#pragma code_seg(".text$007E5900")
bool cSC4View3DWin::GetTerrainQueryEnabled()
{
  return terrainQueryEnabled;
}
#pragma code_seg()
