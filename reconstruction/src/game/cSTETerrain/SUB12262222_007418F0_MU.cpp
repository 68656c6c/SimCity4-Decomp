#include "cSTETerrain.h"
struct TerrainView_007418F0 { void F_00752AF0(unsigned z, unsigned x); }; // 0x752AF0
#pragma code_seg(".text$007418F0")
void cSTETerrain::HideTerrainCell(uint32_t x, uint32_t z, bool hide)
{
    if (x < cellCountX && z < cellCountZ)
    {
        unsigned index = vertexCountX * z + x;
        if (hide)
            vertices[index].flags |= 0x60;
        else
            vertices[index].flags &= ~0x60;
        if (isViewReady) reinterpret_cast<TerrainView_007418F0 *>(view)->F_00752AF0(z, x);
    }
}
#pragma code_seg()
