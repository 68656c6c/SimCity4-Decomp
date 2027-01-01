#include "cSTESurfaceWater.h"

#define CHECK_NEIGHBOR_0073D2B0(bit, k) \
    if (neighbors & bit) { \
        int neighbor = terrain->neighborOffsets[k] + index; \
        if (terrain->vertices[neighbor].height < terrain->vertices[lowest].height) lowest = neighbor; \
    }

#pragma code_seg(".text$0073D2B0")
// Goes downhill from the vertex until there is water or no lower neighbor.
int32_t cSTESurfaceWater::FindLocalMinimumOrWater(int32_t index)
{
    if (vertices[index].depth <= 0.0f)
    {
        int lowest;
        do
        {
            int32_t x, z;
            lowest = index;
            terrain->GetVertex(index, x, z);
            unsigned char neighbors = terrain->GetNeighbors(x, z);
            CHECK_NEIGHBOR_0073D2B0(1, 0)
            CHECK_NEIGHBOR_0073D2B0(2, 1)
            CHECK_NEIGHBOR_0073D2B0(4, 2)
            CHECK_NEIGHBOR_0073D2B0(8, 3)
            CHECK_NEIGHBOR_0073D2B0(0x10, 4)
            CHECK_NEIGHBOR_0073D2B0(0x20, 5)
            CHECK_NEIGHBOR_0073D2B0(0x40, 6)
            CHECK_NEIGHBOR_0073D2B0(0x80, 7)
            if (lowest == index)
                break;
            index = lowest;
        }
        while (vertices[index].depth <= 0.0f);
    }
    else
    {
    }
    return index;
}
#pragma code_seg()
