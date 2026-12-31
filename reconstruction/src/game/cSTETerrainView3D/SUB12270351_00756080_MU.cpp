#include "cIGZMessageTarget.h"
#include "cRZUnknown.h"
#include "cISTETerrainView.h"
#include "SC4Rect.h"
extern int DAT_00b4c744_00756080;                                                  // terrain vertex counts
extern int DAT_00b4c748_00756080;
class cSTETerrainView3D_00756080 : public cIGZMessageTarget, public cRZUnknown, public cISTETerrainView {
public:
    char pad_0x10[0x38];
    bool updateRectEmpty;                                                 // +0x48
    bool waterGlare;                                                      // +0x49
    SC4Rect<int32_t> updateRect;                                                   // +0x4c

    // 0x756000 (integrated): no rectangle means the whole terrain
    void AddUpdateRect_00756080(const SC4Rect<int32_t>* area)
    {
        SC4Rect<int32_t> rect;
        if (!area) {
            rect.left = 0;
            rect.top = 0;
            rect.right = DAT_00b4c744_00756080;
            rect.bottom = DAT_00b4c748_00756080;
        } else
            rect = *area;
        if (updateRectEmpty) {
            updateRectEmpty = false;
            updateRect = rect;
        } else
            updateRect.UnionRect(updateRect, rect);
    }
    virtual void SetWaterGlareStatus(bool enabled);
};
#pragma code_seg(".text$00756080")
void cSTETerrainView3D_00756080::SetWaterGlareStatus(bool enabled)
{
    if (enabled != waterGlare) {
        waterGlare = enabled;
        AddUpdateRect_00756080(0);
    }
}
#pragma code_seg()
