#include <math.h>
#include <vector>
#include "cSTETerrain.h"
extern int DAT_00ab3cd0_00749660[4];            // y steps to the four neighbours
extern int DAT_00ab3ce0_00749660[4];            // x steps to the four neighbours
extern unsigned int DAT_00b0d5f0_00749660;      // smallest region that is kept
#pragma code_seg(".text$00749660")
bool cSTETerrain::LevelAreaStartingAt(int32_t start, float tolerance, uint16_t mask)
{
    float height = vertices[start].height;
    int current = start;
    std::vector<unsigned int> region;
    int next = 0;
    int count = 1;
    region.push_back(current);
    do
    {
        current = region[next++];
        unsigned int x = current % vertexCountX;
        unsigned int y = current / vertexCountX;
        for (int side = 0; side < 4; side++)
        {
            int neighbourX = DAT_00ab3ce0_00749660[side] + x;
            if (neighbourX < 0 || (unsigned int)neighbourX >= vertexCountX)
                continue;
            int neighbourY = DAT_00ab3cd0_00749660[side] + y;
            if (neighbourY < 0 || (unsigned int)neighbourY >= vertexCountZ)
                continue;
            int neighbour = neighbourY * vertexCountX + neighbourX;
            if (!(vertices[neighbour].flags & mask) && vertices[neighbour].height > seaLevel && fabs(vertices[neighbour].height - height) < tolerance)
            {
                vertices[neighbour].flags |= mask;
                region.push_back(neighbour);
                count++;
            }
        }
    } while (next < count);
    if ((unsigned int)count > DAT_00b0d5f0_00749660)
    {
        for (int i = 0; i < count; i++)
            SetAltitude(region[i], height);
        return true;
    }
    mask = ~mask;
    for (int i = 0; i < count; i++)
        vertices[region[i]].flags &= mask;
    return false;
}
#pragma code_seg()
