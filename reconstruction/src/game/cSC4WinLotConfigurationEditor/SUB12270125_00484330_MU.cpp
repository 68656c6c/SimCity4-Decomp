#include "cSC4LotConfiguration.h"
#include "cSC4WinLotConfigurationEditor.h"

// an axis-aligned rectangle on the lot
struct LotRect_00484330
{
    float minX, minZ, maxX, maxZ;
    LotRect_00484330(float x0, float z0, float x1, float z1) : minX(x0), minZ(z0), maxX(x1), maxZ(z1) {}
    bool IsOutside(const LotRect_00484330 &other) const { return maxX < other.minX || minX > other.maxX || maxZ < other.minZ || minZ > other.maxZ; }
};

#pragma code_seg(".text$00484330")
int cSC4WinLotConfigurationEditor::RemoveOutOfBoundsLotConfigurationObjects()
{
    int removed = 0;
    if (!lotConfiguration->objects.empty())
    {
        const LotRect_00484330 lotRect_00484330(0.0f, 0.0f, (float)(lotConfiguration->width * 16), (float)(lotConfiguration->depth * 16));
        std::vector<cSC4LotConfigurationObject>::iterator object = lotConfiguration->objects.begin();
        while (object != lotConfiguration->objects.end())
        {
            if ((object->type == 0 || object->type == 4 || object->type == 1)
                && lotRect_00484330.IsOutside(LotRect_00484330(object->minimumX, object->minimumZ, object->maximumX, object->maximumZ)))
            {
                object = lotConfiguration->objects.erase(object);
                ++removed;
            }
            else
                ++object;
        }
    }
    if (!lotConfiguration->fenceSegments.empty())
    {
        std::vector<SC4Rect<int8_t> >::iterator fence = lotConfiguration->fenceSegments.begin();
        while (fence != lotConfiguration->fenceSegments.end())
        {
            if (fence->right > lotConfiguration->width || fence->bottom > lotConfiguration->depth)
            {
                fence = lotConfiguration->fenceSegments.erase(fence);
                ++removed;
            }
            else
                ++fence;
        }
    }
    if (removed)
    {
        dataHasChanged = true;
        SetTitle();
    }
    return removed;
}
#pragma code_seg()
