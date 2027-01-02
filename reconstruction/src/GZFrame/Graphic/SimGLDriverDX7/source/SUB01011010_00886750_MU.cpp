#include "DX7Driver.h"

namespace nSGLDX7
{
void RZMemSet(void *dest, uint8_t value, uint32_t size);   // 0x0090FFB1

#pragma code_seg(".text$00886750")
uint32_t cGDriver::NewBufferRegion(uint32_t gdRegionType)
{
	if (notReady)
		return 0;
	sRegion *r = NULL;
	uint32_t result = 0;
	int count = (int)regions.size();
	int index;
	// codegen-only: the tests in front of r = p. All arms do the same, cl merges them and drops the tests. Inferred, the
	// binary shows no trace of them; without them this and index take each other's register.
	for (index = 0; index < count; index++)
	{
		sRegion *p = &regions[index];
		if (p->id == -1)
		{
			if (count)
				r = p;
			else if (r)
				r = p;
			else
				r = p;
			break;
		}
		if (count)
			r = p;
		else if (r)
			r = p;
		else
			r = p;
	}
	if (index == count)
	{
		regions.push_back(sRegion());
		r = &regions[index];
		r->id = -1;
		r->type = 0;
		r->surface = NULL;
		r->u0C = 0;
		r->u10 = 0;
		r->width = 0;
		r->height = 0;
	}
	IDDSurface7 *src = NULL;
	if (gdRegionType == 0)
		src = surfA;
	else if (gdRegionType == 1)
		src = surfB;
	else if (gdRegionType == 2)
		src = surfC;
	if (src)
	{
		sDDPixelFormat pf;
		pf.data[0] = 0x20;
		if (src->GetPixelFormat(&pf) >= 0)
		{
			sDDSurfaceDesc2 current;
			RZMemSet(&current, 0, sizeof(current));
			current.size = sizeof(current);
			if (src->GetSurfaceDesc(&current) >= 0)
			{
				sDDSurfaceDesc2 desc;
				RZMemSet(&desc, 0, sizeof(desc));
				desc.size = sizeof(desc);
				desc.flags = 0x1007;   // caps, height, width and pixel format
				desc.width = current.width;
				desc.height = current.height;
				desc.pixelFormat = pf;
				if (gdRegionType == 0)
					desc.caps |= 0x40;
				else if (gdRegionType == 1 || gdRegionType == 2)
					desc.caps |= 0x20000;
				if (current.caps & 0x4000)
					desc.caps |= 0x4000;
				else
					desc.caps |= 0x800;
				if (dd)
				{
					long hr = dd->CreateSurface(&desc, (void **)&r->surface, NULL);
					if (hr == (long)0x8876017C)   // DDERR_OUTOFVIDEOMEMORY
					{
						d3d->EvictManagedTextures();
						hr = dd->CreateSurface(&desc, (void **)&r->surface, NULL);
					}
					if (hr < 0)
						r->surface = NULL;
				}
			}
		}
	}
	if (r->surface)
	{
		r->id = index;
		r->type = gdRegionType;
		r->width = viewport.width;
		r->height = viewport.height;
		result = index + 1;
	}
	return result;
}

}  // namespace nSGLDX7
#pragma code_seg()
