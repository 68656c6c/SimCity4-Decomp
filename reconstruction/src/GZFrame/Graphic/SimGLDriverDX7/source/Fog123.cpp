#include "DX7Driver.h"

namespace nSGLDX7
{

uint32_t PackColor(float r, float g, float b, float a);                  // 0x00881AB0

uint32_t MapHRSlow(long hr);   // 0x00881A90

// Near misses: each differs from the original only in register choice or instruction order.

#pragma code_seg(".text$00883180")
void cGDriver::Fog(uint32_t paramType, const float *params)
{
	devState->Prepare();
	long hr;
	switch (paramType)
	{
	case 0:
		lastError = 1;
		return;
	case 1:
		{
		IDirect3DDevice7 *d = dev;
		hr = d->SetRenderState(0x22, PackColor(params[0], params[1], params[2], params[3]));
	}
		break;
	case 2:
		hr = dev->SetRenderState(0x26, *(const uint32_t *)params);
		break;
	case 3:
		hr = dev->SetRenderState(0x24, *(const uint32_t *)params);
		break;
	case 4:
		hr = dev->SetRenderState(0x25, *(const uint32_t *)params);
		break;
	default:
		return;
	}
	if (hr)
		lastError = MapHRSlow(hr);
}


}  // namespace nSGLDX7
#pragma code_seg()
