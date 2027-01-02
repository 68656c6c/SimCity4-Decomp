#include "cSC4ModelMaker.h"

#pragma code_seg(".text$0048EA00")
int32_t cSC4ModelMaker::GetZoomFromFlag(uint32_t zoomLevels)
{
	if (zoomLevels)
	{
		uint32_t flag = 1;
		for (int32_t i = 0; i < 5; i++, flag <<= 1)
		{
			if (zoomLevels & flag)
				return i;
		}
	}
	return 5;
}
#pragma code_seg()
