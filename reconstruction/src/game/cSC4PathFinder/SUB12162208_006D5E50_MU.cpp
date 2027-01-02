#include "cS3DVector3.h"
#include "cSC4PathFinder.h"

float __cdecl G22Len_006D5E50(const float *a, const float *b);
extern const float kZero_006D5E50_006D5E50;
struct Segment_6D5_006D5E50 { cS3DVector3 a; cS3DVector3 b; };   // one aggregate: keeps a below b in the frame
#pragma code_seg(".text$006D5E50")
// The distance from the cell x, z to the rectangle, 0 inside.
float cSC4PathFinder::DistanceToRectangle(int32_t x, int32_t z, SC4Rect<int32_t> rect)
{
	bool inX = !(x > rect.right || x < rect.left);
	bool inZ = !(z > rect.bottom || z < rect.top);
	if (inX && inZ)
		return kZero_006D5E50_006D5E50;
	if (!inX)
	{
		Segment_6D5_006D5E50 p;
		if (x > rect.right)
		{
			if (inZ)
				return (float)(x - rect.right);
			p.a.x = (float)x; p.a.y = kZero_006D5E50_006D5E50; p.a.z = (float)z;
			p.b.x = (float)rect.right; p.b.y = p.a.y;
			if (z < rect.top)
			{
				p.b.z = (float)rect.top;
				float dist = G22Len_006D5E50(&p.a.x, &p.b.x);
				return dist;   // named result keeps the two call tails apart
			}
			p.b.z = (float)rect.bottom;
			return G22Len_006D5E50(&p.a.x, &p.b.x);
		}
		if (inZ)
			return (float)(rect.left - x);
		p.a.x = (float)x; p.a.y = kZero_006D5E50_006D5E50; p.a.z = (float)z;
		p.b.x = (float)rect.left; p.b.y = p.a.y;
		if (z < rect.top)
		{
			p.b.z = (float)rect.top;
			float dist = G22Len_006D5E50(&p.a.x, &p.b.x);
			return dist;   // named result keeps the two call tails apart
		}
		p.b.z = (float)rect.bottom;
		return G22Len_006D5E50(&p.a.x, &p.b.x);
	}
	if (z < rect.top)
		return (float)(rect.top - z);
	return (float)(z - rect.bottom);
}
#pragma code_seg()
