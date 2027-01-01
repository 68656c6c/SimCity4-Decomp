#include "cSC4CameraControl.h"
#include "cSC4View3DWin.h"

#pragma code_seg(".text$007E57A0")
bool cSC4View3DWin::CanZoomOut()
{
	return cameraControl->GetVirtualZoom() > minZoom;
}
#pragma code_seg()
