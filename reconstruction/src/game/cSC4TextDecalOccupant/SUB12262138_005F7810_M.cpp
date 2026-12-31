#include <stddef.h>
#include <algorithm>
#include "cS3DVector3.h"
#include "cRZAutoRefCount.h"
#include "cIGZSerializable.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "gzcom.h"
#include "cS3DVector2.h"
#include "cISTETerrain.h"
#include "cISCPropertyHolder.h"

struct cTextureSize { unsigned int width, height; };

class cIGZTexture : public cIGZUnknown
{
public:
	virtual void GetDimensions(cTextureSize &size);                                  // +0x0c
};
class cISTEOverlayManager : public cIGZUnknown
{
public:
	virtual int AddDecal(cIGZTexture *texture, const cS3DVector2 &position, float width, float height);   // +0x0c
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void RemoveDecal(int id);                                                // +0x3c
	virtual void vfn_0x40();
	virtual void SetDecalFlags(int id, int flags);                                   // +0x44
	virtual void SetDecalColor(int id, const cS3DVector3 &color);                    // +0x48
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
extern float gDecalHeights[][4];

class cISC4TextDecalOccupant : public cIGZUnknown {};
class cSC4Occupant : public cISCPropertyHolder, public cIGZSerializable, public cISC4Occupant
{
public:
	char pad_0x0c[0x3c - 0x0c];
	cS3DVector3 boundsMin;                     // +0x3c, +0x40 in the text decal
	cS3DVector3 boundsMax;
	char pad_0x54[0x7c - 0x54];
};

class cSC4TextDecalOccupant : public cISC4TextDecalOccupant, public cSC4Occupant
{
public:
	void UpdateDecal();

	float size;                                // +0x80
	int decalId;
	int shadowId;
	int field_0x8c;
	float width;                               // +0x90
	cS3DVector2 position;
	cS3DVector3 color;                         // +0x9c
	int flags;
	int orientation;
	cRZAutoRefCount<cIGZTexture> texture;      // +0xb0
	cRZAutoRefCount<cISTEOverlayManager> decals;
	cRZAutoRefCount<cISTEOverlayManager> shadows;
};
typedef char sc4_assert_size[offsetof(cSC4TextDecalOccupant, texture) == 0xb0 ? 1 : -1];

#pragma code_seg(".text$005F7810")
void cSC4TextDecalOccupant::UpdateDecal()
{
	if (decalId != -1)
	{
		decals->RemoveDecal(decalId);
		decalId = -1;
	}
	if (shadowId != -1)
	{
		shadows->RemoveDecal(shadowId);
		shadowId = -1;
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
		float height = gDecalHeights[gView->GetInfo()->zoom][orientation];
		boundsMin.Set(position.x - halfWidth, altitude - 0.1f, position.y - halfDepth);
		boundsMax.Set(position.x + halfWidth, altitude + 0.1f, position.y + halfDepth);
		decalId = decals->AddDecal(texture, position, width, height);
		if (decalId != -1)
		{
			decals->SetDecalColor(decalId, color);
			decals->SetDecalFlags(decalId, flags);
		}
		shadowId = shadows->AddDecal(texture, position, width, height);
		if (shadowId != -1)
		{
			shadows->SetDecalColor(shadowId, color);
			shadows->SetDecalFlags(shadowId, flags);
		}
		gOccupantManager->MoveOccupant(this, 0);
	}
}
#pragma code_seg()
