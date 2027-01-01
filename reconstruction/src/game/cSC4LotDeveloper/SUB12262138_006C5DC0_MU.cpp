#include "cS3DVector2.h"
#include "cSC4LotDeveloper.h"

namespace SC4GeometryUtilities { float LengthOfLine2D(const float *from, const float *to); }   // 0x005D76A0

#pragma code_seg(".text$006C5DC0")
float cSC4LotDeveloper::GetAreaSlope(const SC4Rect<int32_t> &area, bool includeWater)
{
    SC4Rect<int32_t> vertices(area.left, area.top, area.right + 1, area.bottom + 1);
    float lowest = 3.4028235e+38f;
    float highest = -3.4028235e+38f;
    cS3DVector2 highestAt, lowestAt;
    for (int x = vertices.left; x <= vertices.right; x++)
    {
        for (int z = vertices.top; z <= vertices.bottom; z++)
        {
            float height = GetTerrainAltitudeByVertex(x, z, includeWater);
            if (lowest > height) { lowest = height; lowestAt.x = (float)x; lowestAt.y = (float)z; }
            if (highest < height) { highest = height; highestAt.x = (float)x; highestAt.y = (float)z; }
        }
    }
    float distance = SC4GeometryUtilities::LengthOfLine2D(&lowestAt.x, &highestAt.x);
    if (distance == 0.0f)
        return 0.0f;
    if (distance > 6.0f)
        distance *= 0.25f;
    if (distance > 5.0f)
        distance *= 0.3f;
    if (distance > 4.0f)
        distance *= 0.35f;
    else if (distance > 3.0f)
        distance *= 0.4f;
    return (highest - lowest) / distance;
}
#pragma code_seg()
