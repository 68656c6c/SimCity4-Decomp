#include "cSC4NetworkOccupant.h"

struct tDrawPreferenceValues { char pad_0x00[0x1fc]; int32_t shadowDetail; };                    // the names of the two types are ours
struct tDrawPreferences { char pad_0x00[0x18]; tDrawPreferenceValues *values; };
extern tDrawPreferences *DAT_00b43cc4;

#pragma code_seg(".text$0061E860")
int32_t cSC4NetworkOccupantWithPreBuiltModel::Draw(SC4DrawContext *context, bool highlighted)
{
	int8_t shadowDetail = (int8_t)DAT_00b43cc4->values->shadowDetail;
	if (shadowDetail != lastShadowDetail) {
		UpdateShadow(true);
		lastShadowDetail = shadowDetail;
	}
	return cSC4NetworkOccupant::Draw(context, highlighted);
}
#pragma code_seg()
