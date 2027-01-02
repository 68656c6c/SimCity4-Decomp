#include "cISC4View3DWin.h"
#include "cSC4MySim.h"

extern cISC4View3DWin *gView3DWin;   // 0x00B43DC4

#pragma code_seg(".text$00425150")
// Ends the tool of a Sim, if one is active.
void cSC4MySim::CancelViewInput()
{
	if (gView3DWin)
	{
		if (!mspViewInputControl)
			return;
		if (gView3DWin->GetCurrentViewInputControl() == mspViewInputControl)
			gView3DWin->RemoveCurrentViewInputControl(false);
	}
	mspViewInputControl = 0;
}
#pragma code_seg()
