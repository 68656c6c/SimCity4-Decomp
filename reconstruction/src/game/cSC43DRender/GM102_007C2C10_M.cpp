#include "cSC43DRender.h"

#pragma code_seg(".text$007C2C10")
bool cSC43DRender::SetViewFogEnabled(bool enabled)
{
	if (viewFogEnabled != enabled)
	{
		viewFogEnabled = enabled;
		ForceFullRedraw();
	}
	return true;
}
#pragma code_seg()
