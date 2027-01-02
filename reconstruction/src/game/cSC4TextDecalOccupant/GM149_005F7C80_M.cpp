#include "cISTEOverlayManager.h"
#include "cISTETerrainView.h"
#include "cRZAutoRefCount.h"

namespace SL { cISTETerrainView *TerrainView(); }   // 0x00602160

// Only the fields that the function uses; the whole class: 0x005F7810.
class cSC4TextDecalOccupant
{
public:
	void UpdateOverlayManager();
	void UpdateDecal();   // 0x005F7810

	char pad_0x00[0x84];
	uint32_t decalId;                                // +0x84
	uint32_t waterDecalId;
	bool dynamic;                                    // +0x8c
	char pad_0x8d[0xb4 - 0x8d];
	cRZAutoRefCount<cISTEOverlayManager> decals;     // +0xb4
	cRZAutoRefCount<cISTEOverlayManager> waterDecals;
};
#pragma code_seg(".text$005F7C80")
// Takes the overlay managers of the land (0, or 2 for decals that move) and of the water (1 or 3), then creates the decals again.
void cSC4TextDecalOccupant::UpdateOverlayManager()
{
	if (decalId != -1)
	{
		decals->RemoveOverlay(decalId);
		decalId = -1;
	}
	if (waterDecalId != -1)
	{
		waterDecals->RemoveOverlay(waterDecalId);
		waterDecalId = -1;
	}
	waterDecals = SL::TerrainView()->GetOverlayManager((dynamic != 0) * 2 + 1);
	decals = SL::TerrainView()->GetOverlayManager(dynamic ? 2 : 0);
	UpdateDecal();
}
#pragma code_seg()
