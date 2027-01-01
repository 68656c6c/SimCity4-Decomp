#include "SC4ViewUtilities.h"
#include "cS3DVector3.h"

#pragma code_seg(".text$007F77D0")
void SC4ViewUtilities::ProjectPointToViewCoordinates(float *p)
{
    p[0] = p[0] - position.x;
    p[1] = p[1] - position.y;
    p[2] = p[2] - position.z;
    float x = p[0];
    float z = p[2];
    p[0] = x * cosYaw - z * sinYaw;
    p[2] = x * sinYaw + z * cosYaw;
    float y = p[1];
    float zz = p[2];
    p[1] = y * cosPitch - zz * sinPitch;
    p[2] = zz * cosPitch + y * sinPitch;
}
#pragma code_seg()
#pragma code_seg(".text$007F7850")
void SC4ViewUtilities::ProjectPointToViewportCoordinates(float *v)
{
    ProjectPointToViewCoordinates(v);
    v[0] -= viewLeft; v[0] *= viewToViewportX;
    v[1] = viewTop - v[1]; v[1] *= viewToViewportY;
    v[2] = viewNear + v[2]; v[2] *= viewToViewportZ;
}
#pragma code_seg()
#pragma code_seg(".text$007F78E0")
void SC4ViewUtilities::ProjectPointToViewportCoordinates2D(float *p)
{
	ProjectPointToViewCoordinates(p);
	p[0] -= viewLeft;
	p[0] *= viewToViewportX;
	p[1] = viewTop - p[1];
	p[1] *= viewToViewportY;
}
#pragma code_seg()

// Rounds by adding 1.5 * 2^23, which leaves the integer in the mantissa.
__forceinline int RoundToInt(float value)
{
	float biased = value + 12582912.0f;
	return *reinterpret_cast<int *>(&biased) - 0x4b400000;
}

#pragma code_seg(".text$007F7A40")
void SC4ViewUtilities::ProjectBoundingBoxToViewportRectangle(const float *low, const float *high, int32_t *topLeft, int32_t *bottomRight)
{
	cS3DVector3 corner;
	switch (rotation)
	{
	case 0:
		corner.x = low[0];
		corner.y = high[1];
		corner.z = high[2];
		ProjectPointToViewportCoordinates2D(&corner.x);
		topLeft[0] = RoundToInt(corner.x - 0.5f);
		corner.x = low[0];
		corner.y = high[1];
		corner.z = low[2];
		ProjectPointToViewportCoordinates2D(&corner.x);
		topLeft[1] = RoundToInt(corner.y - 0.5f);
		corner.x = high[0];
		corner.y = high[1];
		corner.z = low[2];
		ProjectPointToViewportCoordinates2D(&corner.x);
		bottomRight[0] = RoundToInt(corner.x);
		corner.x = high[0];
		corner.y = low[1];
		corner.z = high[2];
		ProjectPointToViewportCoordinates2D(&corner.x);
		bottomRight[1] = RoundToInt(corner.y);
		break;
	case 1:
		corner.x = low[0];
		corner.y = high[1];
		corner.z = low[2];
		ProjectPointToViewportCoordinates2D(&corner.x);
		topLeft[0] = RoundToInt(corner.x - 0.5f);
		corner.x = high[0];
		corner.y = high[1];
		corner.z = low[2];
		ProjectPointToViewportCoordinates2D(&corner.x);
		topLeft[1] = RoundToInt(corner.y - 0.5f);
		corner.x = high[0];
		corner.y = high[1];
		corner.z = high[2];
		ProjectPointToViewportCoordinates2D(&corner.x);
		bottomRight[0] = RoundToInt(corner.x);
		corner.x = low[0];
		corner.y = low[1];
		corner.z = high[2];
		ProjectPointToViewportCoordinates2D(&corner.x);
		bottomRight[1] = RoundToInt(corner.y);
		break;
	case 2:
		corner.x = high[0];
		corner.y = high[1];
		corner.z = low[2];
		ProjectPointToViewportCoordinates2D(&corner.x);
		topLeft[0] = RoundToInt(corner.x - 0.5f);
		corner.x = high[0];
		corner.y = high[1];
		corner.z = high[2];
		ProjectPointToViewportCoordinates2D(&corner.x);
		topLeft[1] = RoundToInt(corner.y - 0.5f);
		corner.x = low[0];
		corner.y = high[1];
		corner.z = high[2];
		ProjectPointToViewportCoordinates2D(&corner.x);
		bottomRight[0] = RoundToInt(corner.x);
		corner.x = low[0];
		corner.y = low[1];
		corner.z = low[2];
		ProjectPointToViewportCoordinates2D(&corner.x);
		bottomRight[1] = RoundToInt(corner.y);
		break;
	case 3:
		corner.x = high[0];
		corner.y = high[1];
		corner.z = high[2];
		ProjectPointToViewportCoordinates2D(&corner.x);
		topLeft[0] = RoundToInt(corner.x - 0.5f);
		corner.x = low[0];
		corner.y = high[1];
		corner.z = high[2];
		ProjectPointToViewportCoordinates2D(&corner.x);
		topLeft[1] = RoundToInt(corner.y - 0.5f);
		corner.x = low[0];
		corner.y = high[1];
		corner.z = low[2];
		ProjectPointToViewportCoordinates2D(&corner.x);
		bottomRight[0] = RoundToInt(corner.x);
		corner.x = high[0];
		corner.y = low[1];
		corner.z = low[2];
		ProjectPointToViewportCoordinates2D(&corner.x);
		bottomRight[1] = RoundToInt(corner.y);
		break;
	}
}
#pragma code_seg()
