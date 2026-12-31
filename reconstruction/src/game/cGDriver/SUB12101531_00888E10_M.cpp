#include "DX7Driver.h"

namespace nSGLDX7
{


#pragma code_seg(".text$00888E10")
bool cGDriver::ResetDevice()
{
	if (b254 && dev)
	{
		long hr = dev->EndScene();
		if (hr)
			lastError = MapHR(hr);
		b254 = false;
	}
	if (!CreateDevice())
		return false;
	std::vector<uint32_t> list;
	bool ok = EnumModeCaps(&list);
	sGDMode *dst = &mode;
	*dst = videoModes[dst->index].mode;
	if (!ok)
		return false;
	texMgr->InitFormats(dd, dev, &list);
	devState->Init(this, dd, d3d, dev);
	InitRenderStates();
	GetClientRect((HWND)unknown10C, (RECT *)colorB);
	MapWindowPoints((HWND)unknown10C, NULL, (POINT *)colorB, 2);
	texturesEnabled = true;
	return ok;
}

}  // namespace nSGLDX7
#pragma code_seg()
// submitted: e1-b; model claude-fable-5-2
