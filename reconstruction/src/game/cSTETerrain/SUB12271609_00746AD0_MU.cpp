#include <math.h>
#pragma intrinsic(sqrt)

struct cRZRect { int left, top, right, bottom; };

struct cSTETerrainVertex_00746AD0
{
    float height;
    char pad_0x04[0x1e];
    unsigned short flags;   // +0x22
};

struct cWaterVertex_00746AD0
{
    float depth;
    char pad_0x04[0x18];
    float sediment;         // +0x1c
    float field_0x20;
};

class cSTESurfaceWater_00746AD0
{
public:
    char pad_0x00[0x18];
    cWaterVertex_00746AD0 *vertices;   // +0x18
    void ResetWaterToSeaLevel(const cRZRect &area);   // 0x0073D180
};

extern float gMinErosionRate_00746AD0;      // 0x00B0D5B8
extern float gMaxErosionRate_00746AD0;      // 0x00B0D5BC
extern float gMinErosionSlope_00746AD0;     // 0x00B0D5C0
extern float gMaxErosionSlope_00746AD0;     // 0x00B0D5C4
extern float gRainRate_00746AD0;            // 0x00B0D5A8
extern float gSedimentCapacity_00746AD0;    // 0x00B0D5AC
extern float gDepositionRate_00746AD0;      // 0x00B0D5B0

class cSTETerrain_00746AD0
{
public:
    char pad_0x00[0x24];
    cSTESurfaceWater_00746AD0 *water;      // +0x24
    int width;                    // +0x28
    int height;                   // +0x2c
    char pad_0x30[8];
    int nx;                       // +0x38
    char pad_0x3c[0x30];
    cSTETerrainVertex_00746AD0 *cells;     // +0x6c
    char pad_0x70[0xc];
    float seaLevel;               // +0x7c
    char pad_0x80[4];
    int neighbourOffset[8];       // +0x84

    int GetNeighborWithLowestWaterLevel_00746AD0(int idx);   // 0x00744760
    void DoWaterErosion(const cRZRect *area, int passes);
};
#pragma code_seg(".text$00746AD0")
void cSTETerrain_00746AD0::DoWaterErosion(const cRZRect *area, int passes)
{
    float floodLevel = seaLevel - 15.0f;
    static float diagonalScale = (float)(1.0 / sqrt(2.0));
    float slopeFactor = (gMaxErosionRate_00746AD0 - gMinErosionRate_00746AD0) / (gMaxErosionSlope_00746AD0 - gMinErosionSlope_00746AD0);

    for (int z = area->top; z <= area->bottom; z++)
    {
        int idx = nx * z + area->left;
        for (int x = area->left; x <= area->right; x++, idx++)
        {
            if (cells[idx].height < floodLevel)
                water->vertices[idx].depth = floodLevel - cells[idx].height;
            else
                water->vertices[idx].depth = 0.0f;
            water->vertices[idx].sediment = 0.0f;
        }
    }

    for (int pass = 0; pass < passes; pass++)
    {
        for (z = area->top; z <= area->bottom; z++)
        {
            int idx = nx * z + area->left;
            for (int x = area->left; x <= area->right; x++, idx++)
            {
                if (cells[idx].height > floodLevel)
                {
                    float rain = gRainRate_00746AD0 * cells[idx].height;
                    water->vertices[idx].depth += rain;
                }
            }
        }
        for (z = area->top; z <= area->bottom; z++)
        {
            int idx = nx * z + area->left;
            for (int x = area->left; x <= area->right; x++, idx++)
            {
                cSTETerrainVertex_00746AD0 &cell = cells[idx];
                cWaterVertex_00746AD0 &surface = water->vertices[idx];
                if (water->vertices[idx].depth <= 0.0f)
                    continue;
                if (cell.height < floodLevel)
                {
                    surface.depth = floodLevel - cell.height;
                    continue;
                }
                int target;
                int direction;
                float flow;
                if (z == area->top || z == area->bottom || x == area->left || x == area->right)
                {
                    target = -1;
                    flow = surface.depth;
                }
                else
                {
                    direction = GetNeighborWithLowestWaterLevel_00746AD0(idx);
                    if (direction < 0)
                        continue;
                    target = neighbourOffset[direction] + idx;
                    flow = ((surface.depth + cell.height) - (water->vertices[target].depth + cells[target].height)) * 0.5f;
                    if (flow > surface.depth)
                        flow = surface.depth;
                }
                if (flow > 0.0f)
                {
                    float moved = 0.0f;
                    float capacity = gSedimentCapacity_00746AD0 * flow;
                    if (capacity < surface.sediment)
                    {
                        moved = capacity;
                        surface.sediment -= capacity;
                    }
                    else
                    {
                        float slope;
                        if (target >= 0)
                        {
                            slope = cell.height - cells[target].height;
                            if (direction & 1)
                                slope *= diagonalScale;
                        }
                        else
                            slope = 0.0f;
                        float rate;
                        if (slope <= gMinErosionSlope_00746AD0)
                            rate = gMinErosionRate_00746AD0;
                        else if (slope >= gMaxErosionSlope_00746AD0)
                            rate = gMaxErosionRate_00746AD0;
                        else
                            rate = (slope - gMinErosionSlope_00746AD0) * slopeFactor + gMinErosionRate_00746AD0;
                        if (!(cells[idx].flags & 0x4000))
                        {
                            float eroded = (capacity - surface.sediment) * rate;
                            cell.height -= eroded;
                            moved = eroded + surface.sediment;
                            surface.sediment = 0.0f;
                        }
                    }
                    surface.depth -= flow;
                    if (target >= 0 && cells[target].height > floodLevel)
                    {
                        water->vertices[target].depth += flow;
                        water->vertices[target].sediment += moved;
                    }
                    if (surface.depth <= 0.0f)
                        surface.sediment = 0.0f;
                    else if (surface.sediment > 0.0f && !(cells[idx].flags & 0x4000))
                    {
                        float deposit = gDepositionRate_00746AD0 * surface.sediment;
                        cell.height += deposit;
                        surface.sediment -= deposit;
                    }
                }
            }
        }
    }

    cRZRect bounds;
    bounds.top = area->top - 1;
    bounds.left = area->left - 1;
    bounds.right = area->right + 1;
    bounds.bottom = area->bottom + 1;
    if (bounds.top < 0)
        bounds.top = 0;
    if (bounds.left < 0)
        bounds.left = 0;
    if (bounds.right > width)
        bounds.right = width;
    if (bounds.bottom > height)
        bounds.bottom = height;
    water->ResetWaterToSeaLevel(bounds);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
