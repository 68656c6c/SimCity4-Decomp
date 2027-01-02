// cSC4View3DWin::RemoveCurrentViewInputControl: takes the current input control off the stack and
// restores the cursor of the control below it, or the default cursor.
#include "cIGZCursor.h"
#include "cISC4ViewInputControl.h"
#include "cSC4View3DWin.h"

#pragma code_seg(".text$007E9390")
bool cSC4View3DWin::RemoveCurrentViewInputControl(bool suppressPreviousControlRestore)
{
	cRZAutoRefCount<cISC4ViewInputControl> control(GetCurrentViewInputControl());
	if (control)
	{
		GZReleaseCapture();
		inputControls.pop_back();
		control->Deactivate();
		control->Shutdown();
		control->Release();
		if (!suppressPreviousControlRestore)
		{
			cRZAutoRefCount<cISC4ViewInputControl> next(GetCurrentViewInputControl());
			if (next)
			{
				cIGZCursor *cursor = next->GetCursor();
				SetCursor(cursor, true);
				SendViewInputControlChangeMessage(control, next);
			}
			else
			{
				cIGZCursor *cursor = GetCursorManager()->GetCursor(0xc16c4e1b);
				if (cursor)
					SetCursor(cursor, true);
			}
		}
		return true;
	}
	return false;
}
#pragma code_seg()
