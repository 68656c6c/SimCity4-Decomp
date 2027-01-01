#include "cSTETerrain.h"
typedef unsigned int uint; typedef unsigned char byte; typedef unsigned short ushort;
typedef unsigned long long ulonglong_007415F0;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...); typedef double float10_007415F0;
extern unsigned char DAT_00ab3b80_007415F0;
extern unsigned char DAT_00ab3ba4_007415F0;
extern unsigned char DAT_00b0d58c_007415F0;
extern unsigned char DAT_00b0d5e0_007415F0;
extern unsigned char DAT_00b0d610_007415F0;
extern unsigned char DAT_00b0d698_007415F0;
extern unsigned char DAT_00b0d69c_007415F0;
extern unsigned char DAT_00b0d6a0_007415F0;
extern unsigned char DAT_00b0d6a4_007415F0;
extern unsigned char DAT_00b43ccc_007415F0;
extern unsigned char DAT_00b43ddc_007415F0;
extern unsigned char DAT_00b4bc20_007415F0;
extern unsigned char DAT_00b4bc5c_007415F0;
extern unsigned char DAT_00b4bc60_007415F0;
extern unsigned char DAT_00b4bc90_007415F0;
extern unsigned char DAT_00b4bc9c_007415F0;
extern unsigned char DAT_00b4c670_007415F0;

#pragma code_seg(".text$007415F0")
void cSTETerrain::GetCellCornerAltitudes(uint32_t x, uint32_t z, float *altitudes)
{
    int i1;
    uint cellX = x;
    cSTETerrain *terrain = this;
    if ((cellX < terrain->cellCountX) && (z < terrain->cellCountZ))
    {
        i1 = terrain->vertexCountX * z + cellX;
        *altitudes = terrain->vertices[i1].height;
        altitudes[1] = terrain->vertices[terrain->vertexCountX + i1].height;
        altitudes[2] = terrain->vertices[terrain->vertexCountX + 1 + i1].height;
        altitudes[3] = terrain->vertices[i1 + 1].height;
    }
}
#pragma code_seg()
