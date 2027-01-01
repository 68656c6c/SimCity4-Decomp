#include "cISC4ViewInputControl.h"
#include "cSC4View3DWin.h"

#pragma code_seg(".text$007E8030")
bool cSC4View3DWin::RemoveAllPersistentViewInputControls()
{
	while (!persistentInputControls.empty())
	{
		cISC4ViewInputControl *control = persistentInputControls.back();
		if (control)
		{
			control->Deactivate();
			control->Shutdown();
			control->Release();
		}
		persistentInputControls.pop_back();
	}
	return true;
}
#pragma code_seg()
