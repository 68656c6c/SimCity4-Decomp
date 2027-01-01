#include "SC4ViewUtilities.h"

#pragma code_seg(".text$007F9160")
bool SC4ViewUtilities::GetViewportPointIntersectionWithGroundPlane(int32_t x, int32_t y, float *point)
{
    float direction[3];
    float origin[3];
    ViewportPositionToRay(x, y, origin, direction);
    float t = -(origin[1] / direction[1]);
    point[0] = direction[0] * t + origin[0];
    point[1] = direction[1] * t + origin[1];
    point[2] = direction[2] * t + origin[2];
    return true;
}
#pragma code_seg()
