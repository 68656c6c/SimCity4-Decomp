#include "DX7Driver.h"

namespace nSGLDX7
{

uint32_t MapHRSlow(long hr);   // 0x00881A90

#pragma function(memset)

// NEAR MISSES of cGDriver (work/w13_gen.py head): the buffer-region methods.
//  NewBufferRegion 0x00886750: identical except that esi and edi are swapped
//   (the original keeps this in esi and the region index in edi).
//  ReadBufferRegion 0x008853B0 / DrawBufferRegion 0x008855F0: same operations; the
//   original keeps the region surface / device surface in a stack slot and has a
//   different register allocation (Draw: right/bottom in ebp/ebx, region in esi).

#pragma code_seg(".text$008855F0")
bool cGDriver::DrawBufferRegion(uint32_t region, int32_t x, int32_t y, int32_t width, int32_t height, int32_t destX, int32_t destY)
{
	if (notReady)
		return false;
	int32_t right, bottom;
	if (x >= 0 && y >= 0 && (uint32_t)(right = x + width) <= viewport.width && (uint32_t)(bottom = y + height) <= viewport.height)
	{
		sRegion *r = &regions[region - 1];
		if (right <= r->width && bottom <= r->height)
		{
			long hr = devState->Prepare();
			if (hr)
				lastError = MapHRSlow(hr);
			IDDSurface7 *regionSurface = r->surface;
			if (regionSurface && surfB)
			{
				IDDSurface7 *dst = NULL;
				if (r->type == 0)
					dst = surfA;
				else if (r->type == 1)
					dst = surfB;
				else if (r->type == 2)
					dst = surfC;
				if (dst)
				{
					sRect4i rectD = { destX, destY, width + destX, height + destY };
					sRect4i rectS = { x, y, right, bottom };
					hr = dst->Blt(&rectD, regionSurface, &rectS, 0x1000200, NULL);
					if (hr < 0)
						hr = dst->Blt(&rectD, r->surface, &rectS, 0x1000000, NULL);
					if (hr == (long)0x887601C2)
						r->surface->Restore();
					return hr >= 0;
				}
			}
		}
	}
	return false;
}

}  // namespace nSGLDX7
#pragma code_seg()
