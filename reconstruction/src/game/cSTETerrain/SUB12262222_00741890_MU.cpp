#include "cSTETerrain.h"
struct TerrainView_00741890 { void F_00752AF0(unsigned z, unsigned x); }; // 0x752AF0
#pragma code_seg(".text$00741890")
void cSTETerrain::HideOddTriangle(uint32_t x, uint32_t z, bool hide)
{
    if (x < cellCountX && z < cellCountZ)
    {
        unsigned index = vertexCountX * z + x;
        if (hide)
            vertices[index].flags |= 0x40;
        else
            vertices[index].flags &= ~0x40;
        if (isViewReady) reinterpret_cast<TerrainView_00741890 *>(view)->F_00752AF0(z, x);
    }
}
#pragma code_seg()
