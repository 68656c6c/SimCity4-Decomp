// flags: /O2 /G6
#include "cSC4AutomataManager.h"

// SC4ViewUtilities, as far as it is needed here.
struct cViewer_00506CD0
{
	const SC4Rect<float> &GetBounds() const { return bounds; }

	char pad_0x00[0x3ec];
	SC4Rect<float> bounds;   // +0x3ec
};
extern cViewer_00506CD0 *DAT_00b43dd8;

#pragma code_seg(".text$00506CD0")
bool cSC4AutomataManager::HandleViewChanged()
{
	previousVisibleArea = visibleArea;
	visibleArea = DAT_00b43dd8->GetBounds();
	visibleArea.Inflate(64.0f);
	UpdateZoomAndRotation();
	return true;
}
#pragma code_seg()
