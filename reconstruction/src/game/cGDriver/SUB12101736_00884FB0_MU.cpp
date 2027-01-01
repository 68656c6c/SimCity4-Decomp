#include "DX7Driver.h"

namespace nSGLDX7
{
uint32_t MapHRSlow(long hr);   // 0x00881A90

#pragma code_seg(".text$00884FB0")
void cGDriver::Disable(uint32_t gdDriverState)
{
	uint32_t state;
	switch (gdDriverState)
	{
	case 5:
		stagesDirty = true;
		stages[curStage].enabled = false;
		stages[curStage].dirty = true;
		return;
	case 3:
		devState->Prepare();
		state = kEnable[gdDriverState];   // named first: without it the compiler does not share the two calls
		lastError = MapHR(dev->SetRenderState(state, 1));
		return;
	case 6:
		if (deviceCaps.vertexProcessingCaps & 4)
		{
			devState->Prepare();
			lastError = MapHRSlow(dev->SetRenderState(0x1C, 0));
		}
		return;
	case 7:
		return;
	default:
		devState->Prepare();
		state = kEnable[gdDriverState];
		lastError = MapHR(dev->SetRenderState(state, 0));
		return;
	}
}

}  // namespace nSGLDX7
#pragma code_seg()
