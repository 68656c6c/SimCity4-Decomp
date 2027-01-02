#include "cSC4ModelMaker.h"

#pragma code_seg(".text$0048EA30")
int32_t cSC4ModelMaker::GetRotationFromFlag(uint32_t rotations)
{
	if (rotations)
	{
		uint32_t flag = 1;
		for (int32_t i = 0; i < 4; i++, flag <<= 1)
		{
			if (rotations & flag)
				return i;
		}
	}
	return 4;
}
