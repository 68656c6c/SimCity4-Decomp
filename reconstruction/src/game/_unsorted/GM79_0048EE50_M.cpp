#include "cSC4ModelMaker.h"

#pragma code_seg(".text$0048EE50")
template <> cIS3DModelInstance **SC4ModelArray::New(uint32_t newCount)
{
	if (count == -1)
	{
		count = newCount;
		if (newCount < 10)
			return local;
		return heap = (cIS3DModelInstance **)operator new(newCount * 4);
	}
	return (cIS3DModelInstance **)operator new(newCount * 4);
}
#pragma code_seg()
