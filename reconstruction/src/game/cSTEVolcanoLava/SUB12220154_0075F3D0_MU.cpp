#include "cRZRect.h"
#include "RandomIterator.h"

class cSTEVolcanoLava_0075F3D0
{
public:
    void CreateBurnAroundRegion(int x, int z);
    char pad_0x0[0x20];
    int width;                 // +0x20
    int height;                // +0x24
    char pad_0x28[0x118];
    RandomIterator burnCells;  // +0x140
    int burnRadius;            // +0x170
};
#pragma code_seg(".text$0075F3D0")
void cSTEVolcanoLava_0075F3D0::CreateBurnAroundRegion(int x, int z)
{
    cRZRect bounds(0, 0, width - 1, height - 1);
    cRZRect burn_0075F3D0(x - burnRadius, z - burnRadius, x + burnRadius, z + burnRadius);
    burn_0075F3D0.Intersect(burn_0075F3D0, bounds);
    burnCells.SetUseStep(false);
    burnCells.SetArea(burn_0075F3D0.left, burn_0075F3D0.top, burn_0075F3D0.right, burn_0075F3D0.bottom);
    burnCells.Reset(true);
}
#pragma code_seg()
