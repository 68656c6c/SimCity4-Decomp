#include <math.h>
#include "cGZPersistResourceKey.h"
#include "cIGZMessageTarget2.h"
#include "cISC4PropOccupant.h"
#include "cISC4PropOccupantTerrainDecal.h"
#include "cISTEOverlayManager.h"
#include "cISTETerrainView.h"
#include "cRZAutoRefCount.h"
#include "cS3DVector2.h"
#include "cSC4Occupant.h"
#pragma intrinsic(fabs)

namespace SL { cISTETerrainView *TerrainView(); }   // 0x00602160

// The fields behind cSC4Occupant are of cSC4PropOccupant up to +0x6c. Names of the fields are ours.
class cSC4PropOccupantTerrainDecal : public cISC4PropOccupantTerrainDecal, public cISC4PropOccupant, public cIGZMessageTarget2, public cSC4Occupant
{
public:
	virtual cISC4Occupant *SetAllFlags(uint32_t flags);

	char pad_0x40[0x6c - 0x40];
	uint32_t decalId;                                      // +0x6c
	cGZPersistResourceKey textureKey;                      // +0x70
	float size;                                            // +0x7c
	cS3DVector2 position;                                  // +0x80
	float opacity;                                         // +0x88
	char pad_0x8c[0x94 - 0x8c];
	float fadeSpeed;                                       // +0x94
	char pad_0x98[0x9c - 0x98];
	cRZAutoRefCount<cISTEOverlayManager> overlayManager;   // +0x9c
};
// 0x005447B0, not expanded here.
template <> cRZAutoRefCount<cISTEOverlayManager> &cRZAutoRefCount<cISTEOverlayManager>::operator=(cISTEOverlayManager *q);

#pragma code_seg(".text$005ED8D0")
// Shows or hides the decal when flag 2 (in the renderer) changes, and makes it when it is shown first. A decal that fades
// belongs to overlay manager 2, which is for overlays that change.
cISC4Occupant *cSC4PropOccupantTerrainDecal::SetAllFlags(uint32_t flags)
{
	if ((occupantFlags ^ flags) & 2)
	{
		uint32_t show = flags & 2;
		if (overlayManager)
		{
			overlayManager->SetOverlayEnabled(decalId, show != 0);
		}
		else if (show && textureKey.instance && size > 0.0f)
		{
			if (fabs(fadeSpeed) < 0.1)
				overlayManager = SL::TerrainView()->GetOverlayManager(0);
			else
				overlayManager = SL::TerrainView()->GetOverlayManager(2);
			uint32_t id = overlayManager->AddDecal(textureKey, position, size, 0.0f);
			decalId = id;
			overlayManager->SetOverlayAlpha(id, opacity);
		}
	}
	return cSC4Occupant::SetAllFlags(flags);
}
#pragma code_seg()
