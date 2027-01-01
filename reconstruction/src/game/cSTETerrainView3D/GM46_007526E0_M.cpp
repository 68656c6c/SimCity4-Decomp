#include "cSTESelectedTerrainArea.h"
#include "cSTETerrainView3D.h"

#pragma code_seg(".text$007526E0")
bool cSTETerrainView3D::MarkSelected(const SC4Point<int32_t> &cell, const cGZPersistResourceKey &textureKey, uint8_t orientation, bool isFlipped,
    uint32_t color, int32_t combinerOperation, bool clearPreviousSelections)
{
    if (selectedArea)
        return selectedArea->MarkSelected(cell, textureKey, orientation, isFlipped, color, combinerOperation, clearPreviousSelections);
    return false;
}
#pragma code_seg()
