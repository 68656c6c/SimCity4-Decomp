#include <math.h>
#include "SC4Rect.h"
#include "cSTEOverlayManager.h"

void ClampRect(const SC4Rect<float> &rect, cRZRect &cells);   // 0x00735380, the cells that the rectangle touches: left and top down, right and bottom up

template <class T> inline const T &Min(const T &a, const T &b) { return b < a ? b : a; }
template <class T> inline const T &Max(const T &a, const T &b) { return a < b ? b : a; }

inline int32_t FloorToInt(float value)
{
	float biased = value - 0.5f + 12582912.0f;
	int32_t result = reinterpret_cast<int32_t &>(biased) - 0x4b400000;
	if (value == (float)(result + 1))
		++result;
	return result;
}
inline int32_t CeilToInt(float value)
{
	float biased = (0.5f + value) + 12582912.0f;
	int32_t result = reinterpret_cast<int32_t &>(biased) - 0x4b400000;
	if (value == (float)(result - 1))
		--result;
	return result;
}

// The binary squares the same distance twice, once per radius, for each of the four rows (0x739649 to 0x739678 and the
// same three more times): the product is not shared, as with a by-value inline helper; a plain dz * dz is computed once.
inline float Square(float value) { return value * value; }

extern float gRingWidth;       // 0xB0D4D8, 0.1, the width of the ring as a part of its radius
extern float gRingFirstRow;    // 0xB0D4D4, 0.2, where the rows of the strips end, from the upper and the lower edge, as parts of the radius
extern float gRingSecondRow;   // 0xB0D4D0, 0.4

#pragma code_seg(".text$007394B0")
// A ring of eight rectangles, so that the cells inside the circle are not drawn.
void cSTEOverlayManager::UpdateRingDecalOverlays(const cRingDecal &decal, const SC4Rect<float> &rect, bool redisplay)
{
	float width = rect.right - rect.left;
	float height = rect.bottom - rect.top;
	float centerX = (rect.left + rect.right) * 0.5f;
	float centerZ = (rect.top + rect.bottom) * 0.5f;
	float outerRadius = 0.5 * width;
	float outerSquared = outerRadius * outerRadius;
	float innerRadius = (1.0f - gRingWidth) * width * 0.5;
	float innerSquared = innerRadius * innerRadius;

	cRZRect cells;
	ClampRect(rect, cells);
	int32_t z1 = CeilToInt(gRingFirstRow * height * 0.5) + cells.top;
	int32_t z2 = CeilToInt(gRingSecondRow * height * 0.5) + cells.top;
	int32_t z3 = cells.bottom - CeilToInt(gRingSecondRow * height * 0.5);
	int32_t z4 = cells.bottom - CeilToInt(gRingFirstRow * height * 0.5);

	float outer1 = sqrt(outerSquared - Min(outerSquared, Square(centerZ - z1)));
	float inner1 = sqrt(innerSquared - Min(innerSquared, Square(centerZ - z1)));
	float outer2 = sqrt(outerSquared - Min(outerSquared, Square(centerZ - z2)));
	float inner2 = sqrt(innerSquared - Min(innerSquared, Square(centerZ - z2)));
	float outer3 = sqrt(outerSquared - Min(outerSquared, Square(centerZ - z3)));
	float inner3 = sqrt(innerSquared - Min(innerSquared, Square(centerZ - z3)));
	float outer4 = sqrt(outerSquared - Min(outerSquared, Square(centerZ - z4)));
	float inner4 = sqrt(innerSquared - Min(innerSquared, Square(centerZ - z4)));

	int32_t outerLeft1 = FloorToInt(centerX - outer1);
	int32_t innerLeft1 = CeilToInt(centerX - inner1);
	int32_t innerRight1 = FloorToInt(inner1 + centerX);
	int32_t outerRight1 = CeilToInt(outer1 + centerX);
	int32_t outerLeft2 = FloorToInt(centerX - outer2);
	int32_t innerLeft2 = CeilToInt(centerX - inner2);
	int32_t innerRight2 = FloorToInt(inner2 + centerX);
	int32_t outerRight2 = CeilToInt(outer2 + centerX);
	int32_t outerLeft3 = FloorToInt(centerX - outer3);
	int32_t innerLeft3 = CeilToInt(centerX - inner3);
	int32_t innerRight3 = FloorToInt(inner3 + centerX);
	int32_t outerRight3 = CeilToInt(outer3 + centerX);
	int32_t outerLeft4 = FloorToInt(centerX - outer4);
	int32_t innerLeft4 = CeilToInt(centerX - inner4);
	int32_t innerRight4 = FloorToInt(inner4 + centerX);
	int32_t outerRight4 = CeilToInt(outer4 + centerX);

	cRZRect top(outerLeft1, cells.top, outerRight1, z1);
	cRZRect bottom(outerLeft4, z4, outerRight4, cells.bottom);
	cRZRect left(cells.left, z2, Max(innerLeft2, innerLeft3), z3);
	cRZRect right(Min(innerRight2, innerRight3), z2, cells.right, z3);
	if (left.right > right.left)
		left.right = right.left;
	cells = cRZRect(outerLeft2, z1, innerLeft1, z2);   // top left: the original reuses the slot of the ring's cell rect
	cRZRect bottomLeft(outerLeft3, z3, innerLeft4, z4);
	cRZRect topRight(innerRight1, z1, outerRight2, z2);
	cRZRect bottomRight(innerRight4, z3, outerRight3, z4);

	if (redisplay)
	{
		UpdateStaticOverlayRect(decal.overlays[0], top);
		UpdateStaticOverlayRect(decal.overlays[1], bottom);
		UpdateStaticOverlayRect(decal.overlays[2], left);
		UpdateStaticOverlayRect(decal.overlays[3], right);
		UpdateStaticOverlayRect(decal.overlays[4], cells);
		UpdateStaticOverlayRect(decal.overlays[5], bottomLeft);
		UpdateStaticOverlayRect(decal.overlays[6], topRight);
		UpdateStaticOverlayRect(decal.overlays[7], bottomRight);
	}
	else
	{
		overlays[decal.overlays[0]].cells.Intersect(terrainCells, top);
		overlays[decal.overlays[1]].cells.Intersect(terrainCells, bottom);
		overlays[decal.overlays[2]].cells.Intersect(terrainCells, left);
		overlays[decal.overlays[3]].cells.Intersect(terrainCells, right);
		overlays[decal.overlays[4]].cells.Intersect(terrainCells, cells);
		overlays[decal.overlays[5]].cells.Intersect(terrainCells, bottomLeft);
		overlays[decal.overlays[6]].cells.Intersect(terrainCells, topRight);
		overlays[decal.overlays[7]].cells.Intersect(terrainCells, bottomRight);
	}
}
#pragma code_seg()
