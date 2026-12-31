// flags: o1
// A window that draws its outline; class and members in cGZWinOutline.h.
#include "gzcom.h"
#include "cGZWinOutline.h"

#pragma code_seg(".text$009CBEEE")
void cGZWinOutline::BuildScanlines()
{
	if (scanlinesBuilt)
		return;
	int32_t h = rect24.bottom - rect24.top;
	if (h == 0)
		return;
	scanlines.resize(h);
	for (int32_t y = 0; y < h; y++)
	{
		for (int32_t i = 0; i < pointCount; i++)
		{
			cRZPoint *p = &points[i];
			cRZPoint *q = (i < pointCount - 1) ? p + 1 : points;
			if (p->y == y && q->y == y)
			{
				int32_t prevY = i > 0 ? p[-1].y : points[pointCount - 1].y;
				int32_t nextY = points[(i + 2) % pointCount].y;
				if ((prevY < y && nextY < y) || (prevY > y && nextY > y))
				{
					if (q->x > p->x)
						scanlines[y].push_back(p->x);
					else
						scanlines[y].push_back(q->x);
				}
			}
			else if (q->y != y)
			{
				if (p->y == y)
					scanlines[y].push_back(p->x);
				else if (!((p->y < y && q->y < y) || (p->y > y && q->y > y)))
					scanlines[y].push_back((y - p->y) * (q->x - p->x) / (q->y - p->y) + p->x);
			}
		}
		scanlines[y].sort();
	}
	scanlinesBuilt = true;
}

#pragma code_seg()
