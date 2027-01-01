#include "cSC4LotConfiguration.h"
#include "cSC4WinLotConfigurationEditor.h"

#pragma code_seg(".text$0047B480")
void cSC4WinLotConfigurationEditor::MoveObjectToWithinLotBounds(cSC4LotConfigurationObject *object, bool wholeObject)
{
    float distance;
    float limitX;            // first the width of the lot, then how far the object reaches over it
    SC4Rect<float> lotArea;   // only bottom is used: first the depth of the lot, then how far the object reaches over it
    cSC4LotConfiguration *lot = lotConfiguration;
    limitX = (float)(lot->width << 4);
    lotArea.bottom = (float)(lot->depth << 4);
    if (wholeObject)
    {
        if (object->minimumX < 0.05f)
        {
            distance = 0.05f - object->minimumX;
            object->x = distance + object->x;
            object->minimumX = distance + object->minimumX;
            object->maximumX = distance + object->maximumX;
        }
        if (object->minimumZ < 0.05f)
        {
            distance = 0.05f - object->minimumZ;
            object->z = distance + object->z;
            object->minimumZ = distance + object->minimumZ;
            object->maximumZ = distance + object->maximumZ;
        }
        limitX = limitX - 0.05f;
        if (limitX < object->maximumX)
        {
            limitX = object->maximumX - limitX;
            object->x = object->x - limitX;
            object->minimumX = object->minimumX - limitX;
            object->maximumX = object->maximumX - limitX;
        }
        lotArea.bottom = lotArea.bottom - 0.05f;
        if (!(lotArea.bottom < object->maximumZ))
        {
            goto LAB_0047b61c;
        }
        lotArea.bottom = object->maximumZ - lotArea.bottom;
    }
    else
    {
        if (object->x < 0.05f)
        {
            distance = 0.05f - object->x;
            object->x = distance + object->x;
            object->minimumX = distance + object->minimumX;
            object->maximumX = distance + object->maximumX;
        }
        if (object->z < 0.05f)
        {
            distance = 0.05f - object->z;
            object->z = distance + object->z;
            object->minimumZ = distance + object->minimumZ;
            object->maximumZ = distance + object->maximumZ;
        }
        limitX = limitX - 0.05f;
        if (limitX < object->x)
        {
            limitX = object->x - limitX;
            object->x = object->x - limitX;
            object->minimumX = object->minimumX - limitX;
            object->maximumX = object->maximumX - limitX;
        }
        lotArea.bottom = lotArea.bottom - 0.05f;
        if (!(lotArea.bottom < object->z))
        {
            goto LAB_0047b61c;
        }
        lotArea.bottom = object->z - lotArea.bottom;
    }
    object->z = object->z - lotArea.bottom;
    object->minimumZ = object->minimumZ - lotArea.bottom;
    object->maximumZ = object->maximumZ - lotArea.bottom;
    LAB_0047b61c:
    if (object->x < 0.0f)
    {
        object->x = 0.0f;
    }
}
#pragma code_seg()
