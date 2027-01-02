#include <stddef.h>
#include <algorithm>
#include "cS3DVector3.h"
#include "cRZAutoRefCount.h"
#include "cISC4OccupantManager.h"
#include "cIGZMessageTarget2.h"
#include "cS3DVector2.h"
#include "cISTEOverlayManager.h"
#include "cISTETerrain.h"
#include "cSC4Occupant.h"

struct cTextureSize { unsigned int width, height; };

class cISC4CachedStringTexture : public cIGZUnknown
{
public:
	virtual void GetDimensions(cTextureSize &size);                                  // +0x0c
};
struct cSC4ViewInfo { int pad_0x00[6]; long zoom; };
class cISC4View { public:
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual cSC4ViewInfo *GetInfo(); };                    // +0x28
extern cISTETerrain *gTerrain;
extern cISC4View *gView;
extern cISC4OccupantManager *gOccupantManager;
extern float gDecalTurns[][4];

class cISC4TextDecalOccupant : public cIGZUnknown {};
class cTextDecalPart : public cIGZUnknown {};      // 24 slots, class table 0x00AA5620

class cSC4TextDecalOccupant : public cISC4TextDecalOccupant, public cTextDecalPart, public cIGZMessageTarget2, public cSC4Occupant
{
public:
	void UpdateDecal();

	cS3DVector3 boundsMin;                     // +0x40
	cS3DVector3 boundsMax;
	char pad_0x58[0x80 - 0x58];
	float size;                                // +0x80
	uint32_t decalId;
	uint32_t waterDecalId;
	bool dynamic;                              // +0x8c, 0x005F7C80 then takes the overlay managers for decals that move
	float width;                               // +0x90
	cS3DVector2 position;
	cS3DVector3 color;                         // +0x9c
	float opacity;
	int orientation;
	cRZAutoRefCount<cISC4CachedStringTexture> texture;      // +0xb0
	cRZAutoRefCount<cISTEOverlayManager> decals;
	cRZAutoRefCount<cISTEOverlayManager> waterDecals;
};
typedef char sc4_assert_size[offsetof(cSC4TextDecalOccupant, texture) == 0xb0 ? 1 : -1];

#pragma code_seg(".text$005F7810")
void cSC4TextDecalOccupant::UpdateDecal()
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
	if (texture && IsFlagSet(2))
	{
		cTextureSize dimensions;
		texture->GetDimensions(dimensions);
		width = (float)dimensions.width / (float)dimensions.height * size * 16.0f;
		float halfWidth = width * 0.5f;
		float halfDepth = size * 8.0f;
		float altitude = gTerrain->GetAltitude(position.x, position.y);
		if (orientation == 0)
			std::swap(halfWidth, halfDepth);
		float turns = gDecalTurns[gView->GetInfo()->zoom][orientation];
		boundsMin.Set(position.x - halfWidth, altitude - 0.1f, position.y - halfDepth);
		boundsMax.Set(position.x + halfWidth, altitude + 0.1f, position.y + halfDepth);
		decalId = decals->AddDecal(texture, position, width, turns);
		if (decalId != -1)
		{
			decals->SetOverlayColor(decalId, color);
			decals->SetOverlayAlpha(decalId, opacity);
		}
		waterDecalId = waterDecals->AddDecal(texture, position, width, turns);
		if (waterDecalId != -1)
		{
			waterDecals->SetOverlayColor(waterDecalId, color);
			waterDecals->SetOverlayAlpha(waterDecalId, opacity);
		}
		gOccupantManager->MoveOccupant(this, 0);
	}
}
#pragma code_seg()
