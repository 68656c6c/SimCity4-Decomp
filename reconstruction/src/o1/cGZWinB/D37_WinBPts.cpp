// flags: o1
// A window that draws its outline; class and members in cGZWinOutline.h.
#include "gzcom.h"
#include "cGZWinOutline.h"

#pragma code_seg(".text$009CC050")
bool cGZWinOutline::SetShapePoly(int32_t n, const cRZPoint *pts, bool autosize, bool shrink)
{
	int32_t split = 0;
	delete points;
	pointCount = n;
	points = new cRZPoint[n];
	outlineFlags |= 0x10;
	vertexBounds.left = 0x7FFFFFFF;
	vertexBounds.top = 0x7FFFFFFF;
	vertexBounds.right = 0x80000000;
	{ int32_t *q = &vertexBounds.bottom; *q = 0x80000000; }
	int32_t k = 0;
	for (n = 0; n < pointCount; n++)
	{
		if (pts[n].y < pts[k].y || (pts[n].y == pts[k].y && pts[n].x < pts[k].x))
		{
			split = n;
			k = n;
		}
		if (pts[n].x < vertexBounds.left)
			vertexBounds.left = pts[n].x;
		if (pts[n].y < vertexBounds.top)
			vertexBounds.top = pts[n].y;
		if (pts[n].x > vertexBounds.right)
			vertexBounds.right = pts[n].x;
		if (pts[n].y > vertexBounds.bottom)
			vertexBounds.bottom = pts[n].y;
	}
	for (n = split; n < pointCount; n++)
		points[n - split] = pts[n];
	for (n = 0; n < split; n++)
		points[pointCount - split + n] = pts[n];
	if (autosize)
		ResizeToFitVertexBounds(shrink);
	ClearScanlines();
	BuildScanlines();
	InvalidateSelf();
	return true;
}

#pragma code_seg()
