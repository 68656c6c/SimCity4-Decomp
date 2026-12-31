#include "DX7Driver.h"

namespace nSGLDX7
{

#pragma function(memset)

#pragma code_seg(".text$00885330")
bool cGDriver::DeleteBufferRegion(uint32_t region)
{
	uint32_t index = region - 1;
	if (index < regions.size() && regions[index].id == (int32_t)index)
	{
		sRegion *r = &regions[index];
		{
			if (r->surface)
			{
				r->surface->Release();
				r->surface = NULL;
			}
			r->type = 0;
			r->surface = NULL;
			r->u0C = 0;
			r->u10 = 0;
			r->width = 0;
			r->height = 0;
			r->id = -1;
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$00885790")
uint32_t cGDriver::Unknown08(uint32_t region)
{
	uint32_t index = region - 1;
	if (index <= regions.size() && regions[index].id == (int32_t)index)
		return 1;
	return 0;
}

#pragma code_seg(".text$00886A10")
bool cGDriver::ClearBufferRegions()
{
	int count = (int)regions.size();
	for (int i = 0; i < count; i++)
	{
		if (regions[i].surface)
		{
			regions[i].surface->Release();
			regions[i].surface = NULL;
		}
	}
	regions.clear();
	regions.push_back(sRegion());
	regions[0].id = 0;
	regions[0].type = 0;
	regions[0].surface = NULL;
	regions[0].u0C = 0;
	regions[0].u10 = 0;
	regions[0].width = 0;
	regions[0].height = 0;
	return true;
}

}  // namespace nSGLDX7
#pragma code_seg()
