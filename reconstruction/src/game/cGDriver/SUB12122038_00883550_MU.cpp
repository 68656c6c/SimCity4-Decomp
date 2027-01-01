#include "DX7Driver.h"

namespace nSGLDX7
{
#pragma code_seg(".text$00883550")
void cGDriver::TexStageCoord(uint32_t gdTexCoordSource)
{
	uint32_t index = gdTexCoordSource & 7;
	uint32_t kind = gdTexCoordSource & ~7u;
	uint32_t generation = 0;
	if (kind != 0)
	{
		if (kind != 0x10)
		{
			if (kind != 0x20)
			{
				if (kind != 0x30)
				{
					lastError = 2;
					return;
				}
				generation = 0x30000;
			}
			else
				generation = 0x10000;
		}
		else
			generation = 0x20000;
	}
	CHECK(devState->Prepare());
	if (index >= 8)
		lastError = 2;
	else
		CHECK(dev->SetTextureStageState(curStage, 0xB, generation | index));
}

}
#pragma code_seg()
