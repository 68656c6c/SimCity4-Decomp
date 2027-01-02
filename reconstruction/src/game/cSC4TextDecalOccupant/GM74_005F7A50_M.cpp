#include "cISTEOverlayManager.h"
#include "cS3DVector2.h"

// Our name for cSC4TextDecalOccupant with only the fields that the function uses; the whole class: 0x005F7810.
class cTextDecalOccupantPart
{
public:
	void MoveDecal();

	char pad_0x00[0x84];
	uint32_t decalId;                 // +0x84
	uint32_t waterDecalId;
	bool dynamic;                     // +0x8c
	char pad_0x8d[0x94 - 0x8d];
	cS3DVector2 position;             // +0x94
	char pad_0x9c[0xb4 - 0x9c];
	cISTEOverlayManager *decals;      // +0xb4
	cISTEOverlayManager *waterDecals;
};
#pragma code_seg(".text$005F7A50")
void cTextDecalOccupantPart::MoveDecal()
{
	if (dynamic)
	{
		if (decalId != -1)
			decals->MoveDecal(decalId, position);
		if (waterDecalId != -1)
			waterDecals->MoveDecal(waterDecalId, position);
	}
}
#pragma code_seg()
