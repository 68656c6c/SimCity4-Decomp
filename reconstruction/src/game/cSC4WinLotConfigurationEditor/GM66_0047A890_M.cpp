#include "cSC4WinLotConfigurationEditor.h"

#pragma code_seg(".text$0047A890")
bool cSC4WinLotConfigurationEditor::DoEditMouseUpL(int32_t x, int32_t y, uint32_t flags)
{
	if (dragging)
	{
		dragging = false;
		if (GZAmCapturing())
			GZReleaseCapture();
	}
	return true;
}
#pragma code_seg()
