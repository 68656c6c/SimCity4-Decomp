#include "cSC4LotConfiguration.h"
#include "cSC4WinLotConfigurationEditor.h"

inline bool operator==(const SC4Rect<int8_t> &a, const SC4Rect<int8_t> &b) { return a.left == b.left && a.top == b.top && a.right == b.right && a.bottom == b.bottom; }

#pragma code_seg(".text$0047E890")
void cSC4WinLotConfigurationEditor::ToggleFence(const SC4Rect<int8_t> &fence)
{
    cSC4LotConfiguration *lot = lotConfiguration;
    for (int i = 0, count = lot->fenceSegments.size(); i < count; ++i)
    {
        if (lot->fenceSegments[i] == fence)
        {
            lotConfiguration->fenceSegments.erase(lotConfiguration->fenceSegments.begin() + i);
            DrawCurrentLotConfiguration();
            InvalidateSelfAndParents();
            return;
        }
    }
    lot->fenceSegments.push_back(fence);
    DrawCurrentLotConfiguration();
    InvalidateSelfAndParents();
}
#pragma code_seg()
