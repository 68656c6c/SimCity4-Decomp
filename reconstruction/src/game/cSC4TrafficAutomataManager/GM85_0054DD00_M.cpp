#include "cSC4TrafficAutomataManager.h"
#include "cISC4View3DWin.h"

extern cISC4View3DWin *DAT_00b43dc4;

#pragma code_seg(".text$0054DD00")
bool cSC4TrafficAutomataManager::IsLayerVisible(int32_t layer)
{
	int32_t viewLevel = DAT_00b43dc4->GetCurrentViewLevel();
	bool visible = false;
	switch (layer)
	{
	case 1:
	case 2:
	case 3:
	case 4:
	case 5:
	case 7:
	case 8:
	case 9:
	case 10:
		visible = viewLevel == 1;
		break;
	case 6:
		visible = viewLevel == 2;
	}
	return visible;
}
#pragma code_seg()
