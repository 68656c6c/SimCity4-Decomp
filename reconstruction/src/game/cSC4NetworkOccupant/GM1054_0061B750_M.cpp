#include "cSC4NetworkOccupant.h"
#include "SC4MessageIDs.h"

#pragma code_seg(".text$0061B750")
void cSC4NetworkOccupant::SetTranslucency(bool translucent, uint8_t alpha)
{
	SC4DrawAttributes attributes = GetDrawAttributes();
	uint8_t newAlpha;
	if (translucent) {
		newAlpha = alpha;
		attributes.flags |= 2;
	} else {
		newAlpha = 0xff;
		attributes.flags &= ~2;
	}
	for (int corner = 0; corner < 4; corner++)
		corners[corner].alpha = newAlpha;
	attributes.opacity = corners[0].alpha * (1.0f / 255.0f);
	SetDrawAttributes(attributes);
	PostOccupantMessage(kSC4MessageChangeOccupant, 0);
}
#pragma code_seg()
