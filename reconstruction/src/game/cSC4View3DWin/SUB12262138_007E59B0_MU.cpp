#include "cISC4Simulator.h"
#include "cIGZBuffer.h"
#include "cIGZWinBtn.h"
#include "cSC4View3DWin.h"

#pragma code_seg(".text$007E59B0")
void cSC4View3DWin::UpdateSpeedButtons()
{
	int speed = 0;
	bool paused = true;
	if (simulator)
	{
		speed = simulator->GetSimSpeed();
		paused = simulator->IsPaused();
	}
	if (mainWindow)
	{
		uint32_t buttonIDs[3];
		int buttonSpeeds[3];
		buttonIDs[0] = 0x6a4fbb31;
		buttonIDs[1] = 0x4a4fbb60;
		buttonIDs[2] = 0x8998bbdf;
		buttonSpeeds[0] = 0;
		buttonSpeeds[1] = 1;
		buttonSpeeds[2] = 2;
		for (int i = 0; i < 3; ++i)
		{
			cIGZWinBtn *button = 0;
			if (mainWindow->GetChildAsRecursive(buttonIDs[i], 0x8810, reinterpret_cast<void **>(&button)))
			{
				cRZRect area;
				cIGZBuffer *image;
				button->SetBtnFlag(1, speed == buttonSpeeds[i]);
				button->GetImageArea(area);
				button->GetBuffer(image);
				// The image holds two rows: the running one above the paused one.
				uint32_t rowHeight = static_cast<uint32_t>(image->Height()) >> 1;
				int top = paused ? rowHeight : 0;
				if (area.top != top || area.bottom != static_cast<int>(top + rowHeight))
				{
					area.top = top;
					area.bottom = top + rowHeight;
					area.left = 0;
					area.right = image->Width();
					button->SetStyle(button->GetStyle(), image, &area);
				}
				button->Release();
			}
		}
	}
}
#pragma code_seg()
