#include "cSC4LotConfiguration.h"
#include "cSC4WinLotConfigurationEditor.h"

#pragma code_seg(".text$0047B100")
void cSC4WinLotConfigurationEditor::SetSelectedLotConfigurationObject(cSC4LotConfigurationObject *object)
{
	if (selectedObject != object)
	{
		if (dragging)
		{
			dragging = false;
			if (GZAmCapturing())
				GZReleaseCapture();
		}
		selectedObject = object;
		if (object)
		{
			cSC4LotConfiguration *lot = lotConfiguration;
			selectedObjectIndex = -1;
			for (uint32_t i = 0; i < lotConfiguration->objects.size(); i++)
			{
				if (object == &lot->objects[i])
					selectedObjectIndex = i;
			}
			if (selectedObjectIndex == -1)
				selectedObjectIndex = 0;
		}
		else
		{
			selectedObjectIndex = 0;
		}
	}
}
#pragma code_seg()
