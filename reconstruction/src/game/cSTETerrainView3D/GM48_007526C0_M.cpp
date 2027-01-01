#include "cSTESelectedTerrainArea.h"
#include "cSTETerrainView3D.h"

#pragma code_seg(".text$007526C0")
bool cSTETerrainView3D::MarkSelected(const SC4Point<int32_t> &cell, const cGZPersistResourceKey &textureKey, uint8_t orientation, bool isFlipped,
    int32_t color, uint8_t alpha, bool clearPreviousSelections)
{
    if (selectedArea)
        return selectedArea->MarkSelected(cell, textureKey, orientation, isFlipped, color, alpha, clearPreviousSelections);
    return false;
}
#pragma code_seg()
