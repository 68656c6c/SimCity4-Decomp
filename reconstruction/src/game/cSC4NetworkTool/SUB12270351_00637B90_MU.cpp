#include "cSC4NetworkTool.h"

typedef cSC4NetworkCellInfo::tHeightRange tHeightRange;

inline void Include(tHeightRange &range, const float &height)
{
	if (height < range.low)
		range.low = height;
	else if (range.high < height)
		range.high = height;
}
inline void Clamp(tHeightRange &range, const tHeightRange &limits)
{
	if (range.low < limits.low)
		range.low = limits.low;
	if (range.high > limits.high)
		range.high = limits.high;
	if (range.high < range.low && range.low - range.high <= 0.01f)
		range.high = range.low;
}
// the range between two heights given in any order
inline void SetSpan(tHeightRange &range, float a, const float &b)
{
	if (a > b) { range.low = b; range.high = a; }
	else { range.high = b; range.low = a; }
}

struct Plane_00637B90 { float a, b, c, d; };    // a*x + b*y + c*z + d = 0
extern const unsigned DAT_00aa8b30_00637B90[4];   // corner x offsets
extern const unsigned DAT_00aa8b20_00637B90[4];   // corner z offsets
#pragma code_seg(".text$00637B90")
void cSC4NetworkTool::ApplyPlaneConstraintToRegularCells(std::vector<tImmovablePortion> &portions)
{
    int high = -1;
    bool valid = false;
    float lowHeight, highHeight;
    float scale;
    Plane_00637B90 plane;
    for (int i = 0; i < validStepCount; ++i)
    {
        if (steps[i].type != 0)
            continue;
        if (i > high || !valid)
        {
            int low = -1;
            high = 0x7fffffff;
            for (std::vector<tImmovablePortion>::iterator it = portions.begin(); it != portions.end(); ++it)
            {
                if (it->lastStep < i && low < it->lastStep)
                {
                    low = it->lastStep;
                    lowHeight = it->endHeight;
                }
                if (it->firstStep > i && high > it->firstStep)
                {
                    high = it->firstStep;
                    highHeight = it->startHeight;
                }
            }
            if (low == -1)
            {
                low = i;
                lowHeight = 0.0f;
            }
            if (high == 0x7fffffff)
            {
                high = validStepCount - 1;
                highHeight = 0.0f;
            }
            ComputeReferencePlaneForVertexMovement(&plane.a, low, high, lowHeight, highHeight);
            if (plane.b == 0.0f)
                return;
            valid = true;
            scale = -1.0f / plane.b;
        }
        for (unsigned j = steps[i].first; j <= steps[i].last; ++j)
        {
            const SC4Point<uint32_t> &position = draggedCells[j];
            unsigned key = (position.y << 16) + position.x;
            cSC4NetworkCellInfo *cell = GetCellInfo(key);
            float *height = cell->heights;
            tHeightRange *allowed = cell->allowedHeights;
            for (int k = 0; k < 4; ++k, ++height, ++allowed)
            {
                float x = (float)(DAT_00aa8b30_00637B90[k] + cell->x) * cellSize;
                float z = (float)(DAT_00aa8b20_00637B90[k] + cell->z) * cellSize;
                float y = (x * plane.a + z * plane.c + plane.d) * scale;
                tHeightRange limits;
				limits.low = y - placementParams.heightTolerance;
				limits.high = y + placementParams.heightTolerance;
                Include(limits, *height);
                Clamp(allowed[0], limits);
                SetSpan(allowed[4], y, *height);   // the spans follow the four allowed ranges
            }
        }
    }
}
#pragma code_seg()
