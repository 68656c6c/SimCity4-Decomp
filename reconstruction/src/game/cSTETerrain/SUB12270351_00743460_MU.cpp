#include "cSTETerrain.h"
#include "SC4Point.h"
#pragma code_seg(".text$00743460")
void cSTETerrain::RedisplayTerrain(bool isShapeChanged, bool isAppearanceChanged, const SC4Point<int32_t> &corner, const SC4Point<int32_t> &otherCorner, uint32_t flags)
{
    SC4Rect<int32_t> area;
    if (corner.x > otherCorner.x) { area.left = otherCorner.x; area.right = corner.x; } else { area.left = corner.x; area.right = otherCorner.x; }
    if (corner.y > otherCorner.y) { area.top = otherCorner.y; area.bottom = corner.y; } else { area.top = corner.y; area.bottom = otherCorner.y; }
    area.right++;
    area.bottom++;
    if (static_cast<uint32_t>(area.right) > cellCountX)
        area.right = cellCountX;
    if (static_cast<uint32_t>(area.bottom) > cellCountZ)
        area.bottom = cellCountZ;
    RedisplayTerrain(isShapeChanged, isAppearanceChanged, area, flags);
}
#pragma code_seg()
