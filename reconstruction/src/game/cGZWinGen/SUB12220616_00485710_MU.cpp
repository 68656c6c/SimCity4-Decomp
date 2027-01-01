#include "cSC4LotConfiguration.h"
#include "cSC4WinLotConfigurationEditor.h"

#pragma code_seg(".text$00485710")
bool cSC4WinLotConfigurationEditor::GZOnKeyDown(uint32_t key, uint32_t modifiers)
{
	if (!IsMouseCaptured())
	{
		dragging = false;
		bool shift = (modifiers & 1) != 0;
		bool control = (modifiers & 2) != 0;
		bool alt = (modifiers & 4) != 0;
		if (key == 0x1b)
		{
			currentTool = 0;
			SetCursor(selectCursor, true);
		}
		else if (key == 'C')
		{
			if (++lotCondition == 7)
				lotCondition = 0;
			Refresh3DView();
		}
		else if (key == 'B')
			DoAddNewBuilding();
		else if (key == 'T')
			DoAddNewLotBaseTexture();
		else if (key == 'P')
			DoAddNewProp(!shift, !(control && !shift));
		else if (key == 'F')
		{
			if (!shift && !control)
				DoAddNewFlora();
			else
				SelectFenceTool();
		}
		else if (key == 'S')
		{
			if (control)
			{
				if (shift)
					SaveAs(false, true, true);
				else if (alt)
					SaveAs(true, true, true);
				else
					Save(true, true);
			}
		}
		else if (key == 'G')
			GoTo3DView();
		else if (key == 'R')
			Refresh3DView();
		else if (key == 0x70)
			DoShowHelpUI(0);
		else if (selectedObject)
		{
			if (key == 0x25)
				MoveObject(selectedObject, key, modifiers);
			else if (key == 0x26)
				MoveObject(selectedObject, key, modifiers);
			else if (key == 0x27)
				MoveObject(selectedObject, key, modifiers);
			else if (key == 0x28)
				MoveObject(selectedObject, key, modifiers);
			else if (key == 0x21 || key == 0x22)
				RotateObject(selectedObject, key, modifiers);
			else if (key == 'M')
				MirrorObject(selectedObject, key, modifiers);
			else if (key == 'D')
			{
				if (control)
					DuplicateObject(*selectedObject, key, modifiers);
			}
			else if (key == 0x2e || key == 8)
				DeleteLotConfigurationObject(selectedObject, true);
			else if (key == 0x24)
			{
				if (selectedObject->y != 0.0f)
				{
					selectedObject->y = 0.0f;
					dataHasChanged = true;
					SetTitle();
					TriggerLotConfigurationRedraw();
				}
			}
			else if (key == 'N')
				CycleSelectedObject();
		}
	}
	return true;
}
#pragma code_seg()
