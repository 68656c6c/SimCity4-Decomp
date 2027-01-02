#include "DX7Driver.h"

namespace nSGLDX7
{

extern const uint32_t kFogMap[];         // 0x00AC45F8

// Near misses: each differs from the original only in register choice or instruction order.

#pragma code_seg(".text$00883100")
void cGDriver::Fog(uint32_t paramType, uint32_t param)
{
	devState->Prepare();
	if (deviceCaps.vertexProcessingCaps & 4)
	{
		switch ((int)paramType)
		{
		case 1:
		case 2:
		case 3:
		case 4:
			lastError = 1;
			return;
		case 0:
			{ IDirect3DDevice7 *d = dev; uint32_t v = kFogMap[param]; CHECK(d->SetRenderState(0x8C, v)); }
		}
	}
	else
		lastError = 3;
}







// quad list to triangle list





// triangle strip to triangle list



// bytes per element of a driver type (inferred meaning)








}  // namespace nSGLDX7
#pragma code_seg()
