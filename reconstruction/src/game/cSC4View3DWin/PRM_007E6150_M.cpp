#include "cISC4App.h"
#include "cSC4CameraControl.h"
#include "cSC4View3DWin.h"

class SC4Preferences { public: char unknown_0x000[0xf10]; uint8_t field_0xF10; };
extern cISC4App *DAT_00b43c94;

#pragma code_seg(".text$007E6150")
bool cSC4View3DWin::SetZoomLimits(int32_t lower, int32_t upper)
{
	minZoom = lower;
	maxZoom = upper;
	if (5 <= upper)
	{
		SC4Preferences *preferences = DAT_00b43c94->GetPreferences();
		int value = 2;
		SC4Preferences *tested = preferences;   // without the second pointer the bytes differ
		if (tested)
			value = tested->field_0xF10;
		maxZoom = (value > 0) + 4;
	}
	int zoom = cameraControl->GetVirtualZoom();
	int newZoom;
	if (zoom < lower)
	{
		newZoom = lower;
	}
	else
	{
		if (zoom > upper)
		{
			newZoom = upper;
		}
		else
		{
			return true;
		}
	}
	if (newZoom != zoom)
	{
		SetZoom(newZoom);
	}
	return true;
}
#pragma code_seg()
