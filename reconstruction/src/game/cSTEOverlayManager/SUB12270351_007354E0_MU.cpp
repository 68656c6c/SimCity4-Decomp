#include "cSTEOverlayManager.h"

// What is known of it here; the names are ours.
class cS3DBoundingBox
{
public:
	cS3DVector3 low, high;
};

// Rounds to nearest by adding 1.5 * 2^23 and reading the mantissa.
inline int RoundToInt(float value)
{
	float biased = value + 12582912.0f;
	return *reinterpret_cast<int *>(&biased) - 0x4b400000;
}
inline int FloorToInt(float value)
{
	int result = RoundToInt((float)(value - 0.5f));
	if (value == static_cast<float>(result + 1))
		result = result + 1;
	return result;
}
inline int CeilToInt(float value)
{
	int result = RoundToInt((float)(value + 0.5f));
	if (value == static_cast<float>(result - 1))
		result = result - 1;
	return result;
}

#pragma code_seg()
#pragma code_seg(".text$007354E0")
void cSTEOverlayManager::CalcShadowTerrainRect(const cS3DVector3 &direction, int32_t vertexCount, const cS3DVector3 *positions, const cS3DBoundingBox &bounds, cRZRect *cells)
{
	int left = FloorToInt((bounds.low.x + 0.07f) * cellsPerMeter);
	int right = CeilToInt((bounds.high.x - 0.07f) * cellsPerMeter);
	int top = FloorToInt((bounds.low.z + 0.07f) * cellsPerMeter);
	int bottom = CeilToInt((bounds.high.z - 0.07f) * cellsPerMeter);
	int shadowLength = CeilToInt((bounds.high.y - bounds.low.y) * 0.0625f);
	cRZRect rect;
	if (direction.x > 0.0f)
	{
		if (direction.z > 0.0f)
		{
			rect.left = left;
			rect.right = right + shadowLength;
			rect.bottom = bottom + shadowLength;
			rect.top = top;
		}
		else
		{
			rect.left = left;
			rect.right = right + shadowLength;
			rect.bottom = bottom;
			rect.top = top - shadowLength;
		}
	}
	else
	{
		if (direction.z > 0.0f)
		{
			rect.left = left - shadowLength;
			rect.right = right;
			rect.bottom = bottom + shadowLength;
			rect.top = top;
		}
		else
		{
			rect.left = left - shadowLength;
			rect.right = right;
			rect.bottom = bottom;
			rect.top = top - shadowLength;
		}
	}
	rect.Intersect(terrainCells, rect);
	*cells = rect;
}
#pragma code_seg()
