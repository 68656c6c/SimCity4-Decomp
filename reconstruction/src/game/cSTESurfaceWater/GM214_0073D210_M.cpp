#include <algorithm>
#include "cSTESurfaceWater.h"

#pragma code_seg(".text$0073D210")
// The smallest depth at the four corners of the cell.
float cSTESurfaceWater::GetWaterDepthForCell(int32_t x, int32_t z) const
{
    int index = terrain->GetVertIndex(x, z);
    float lowest = vertices[index].depth;
    index++;
    float depth = vertices[index].depth; if (depth < lowest) lowest = depth;
    index += terrain->vertexCountX;
    depth = vertices[index].depth; if (depth < lowest) lowest = depth;
    depth = vertices[index - 1].depth; if (depth < lowest) lowest = depth;
    return std::max(0.0f, lowest);
}
#pragma code_seg()
