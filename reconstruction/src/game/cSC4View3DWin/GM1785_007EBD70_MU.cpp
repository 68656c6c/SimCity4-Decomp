#include "cISC4ViewInputControl.h"
#include "cSC4View3DWin.h"

#pragma code_seg(".text$007EBD70")
bool cSC4View3DWin::SetCurrentViewInputControl(cISC4ViewInputControl *control, int32_t operation)
{
	if (control)
		control->SetWindow(this);
	cRZAutoRefCount<cISC4ViewInputControl> current(GetCurrentViewInputControl());
	SendViewInputControlChangeMessage(current, control);
	if (operation == 1)
		RemoveCurrentViewInputControl(false);
	else if (operation == 2)
		RemoveAllViewInputControls(false);
	current = GetCurrentViewInputControl();
	if (current)
	{
		current->OnMouseExit();
		current->Deactivate();
	}
	if (control && control->Init())
	{
		control->AddRef();
		inputControls.push_back(control);
		control->Activate();
		cIGZCursor *cursor = control->GetCursor();
		if (cursor)
			SetCursor(cursor, true);
	}
	return true;
}
#pragma code_seg()
