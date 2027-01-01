#include "SC4ViewUtilities.h"
#include "cGZPersistResourceKey.h"
#include "cISC4City.h"
#include "cISC4LightingManager.h"
#include "cISC4NetworkManager.h"
#include "cISTETerrain.h"
#include "cISTETerrainView.h"
#include "cS3DVector2.h"
#include "cSC4NetworkOccupant.h"

// Class table 0x00AB39E8. Only slots 9, 10 and 15 are named; cl puts the overload that is declared last first.
class cISTEOverlayManager : public cIGZUnknown
{
public:
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
	virtual int32_t AddShadowDecal(uint32_t texture, const cS3DVector2 &position, float size, float turns, bool flipped);   // +0x28, 0x00735480
	virtual int32_t AddShadowDecal(const cGZPersistResourceKey &texture, const cS3DVector2 &position, float size, float turns, bool flipped);   // +0x24, 0x0073B3B0
	virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void RemoveOverlay(uint32_t id);   // +0x3c
};
struct tPreferenceValues { char pad_0x00[0x1fc]; int32_t shadowDetail; };                    // the names of the two types are ours
struct tPreferences { char pad_0x00[0x18]; tPreferenceValues *values; };
extern tPreferences *DAT_00b43cc4;
extern cISC4City *DAT_00b43cec;
extern cISTETerrain *DAT_00b43cf4;
extern SC4ViewUtilities *DAT_00b43dd8;
extern cISC4LightingManager *DAT_00b43ddc;
extern int g_tblA0061E340_0061E340[4];
extern int g_tblB0061E340_0061E340[4];
namespace SL { cISC4NetworkManager *NetworkManager(); }   // 0x00602680
template <class T> __forceinline const T& Min61_0061E340(const T& a, const T& b) { return (b < a) ? b : a; }
template <class T> __forceinline const T& Max61_0061E340(const T& a, const T& b) { return (a < b) ? b : a; }

// The inner blocks are needed: without them cl gives the locals other places on the stack.
#pragma code_seg(".text$0061E340")
void cSC4NetworkOccupantWithPreBuiltModel::UpdateShadow(bool force)
{
	int detail = DAT_00b43cc4->values->shadowDetail;
	bool ok = IsFlagSet(1) && IsFlagSet(4) && detail > 2;
	bool create = ((shadowID == -1 && waterShadowID == -1) || force) && ok;
	bool destroy = (shadowID != -1 || waterShadowID != -1) && (create || force || !ok);
	if (!create && !destroy)
	{
		return;
	}
	if (!DAT_00b43cec)
	{
		return;
	}
	cISTETerrain *cityTerrain = DAT_00b43cec->GetTerrain();
	if (!cityTerrain)
	{
		return;
	}
	cISTETerrainView *terrainView = cityTerrain->GetView();
	if (!terrainView)
	{
		return;
	}
	cISTEOverlayManager *landOverlays = terrainView->GetOverlayManager(0);
	cISTEOverlayManager *waterOverlays = terrainView->GetOverlayManager(1);
	if (!landOverlays || !waterOverlays)
	{
		return;
	}
	if (destroy)
	{
		if (shadowID != -1)
		{
			if (shadowID != -2)
			{
				landOverlays->RemoveOverlay(shadowID);
			}
			shadowID = -1;
		}
		if (waterShadowID != -1)
		{
			if (waterShadowID != -2)
			{
				waterOverlays->RemoveOverlay(waterShadowID);
			}
			waterShadowID = -1;
		}
	}
	if (!create)
	{
		return;
	}
	cISC4LightingManager *lighting = DAT_00b43ddc;
	if (!lighting)
	{
		return;
	}
	if (lighting->IsNight())
	{
		return;
	}
	int32_t zoom, rotation;
	DAT_00b43dd8->GetZoomAndRotation(zoom, rotation);
	uint32_t cellX, cellZ;
	GetOccupiedCell(cellX, cellZ);
	cS3DVector3 shadow;
	lighting->GetShadowDirection(shadow);
	float dx = shadow.x * (1.0f / shadow.y) * 0.0f;
	{
		float dz = (1.0f / shadow.y) * shadow.z * 0.0f;
		uint32_t texture = PieceId();
		{
			uint8_t rotationAndFlip = GetRotationAndFlip();
			if (shadowTexture)
			{
				texture = shadowTexture;
				rotationAndFlip = shadowRotationAndFlip;
			}
			texture += zoom;
			{
				cGZPersistResourceKey key;
				key.type = 0x7ab50e44;
				key.group = 0x2bc2759a;
				key.instance = texture;
				key.instance = SL::NetworkManager()->MapShadowTexture(key.instance, rotationAndFlip, GetNetworkFlag() & 0x1fff, GetEdgeStore()->GetRaisedEdgeTypeConfig());
				shadowID = -2;
				waterShadowID = -2;
				if (!key.instance)
				{
					return;
				}
				uint32_t flags = networkFlags;
				cISTETerrain *terrain = DAT_00b43cf4;
				{
					float highest, lowest;	// how far the corners stand above the ground
					highest = 0.0f;
					lowest = 100000.0f;
					if ((flags & 0x40000) && !(flags & 0x304))
					{
						tVertex *corner = corners;
						int i;
						i = 0;
						while (i < 4)
						{
							float d = corner->y - terrain->GetAltitudeAtVertex(g_tblA0061E340_0061E340[i] + cellX, g_tblB0061E340_0061E340[i] + cellZ);
							lowest = Min61_0061E340(lowest, d);
							highest = Max61_0061E340(highest, d);
							i++, corner++;
						}
						if (!(lowest > 8.0f) && !(highest - lowest > 5.8f))
						{
							return;
						}
					}
				}
				{
					uint8_t value = rotationAndFlip;
					uint32_t quarters = value & 3;
					{
						uint32_t turns;
						{
							bool flip = (value >> 7) != 0;
							if (flip)
							{
								turns = (quarters - 2) & 3;
							}
							else
							{
								turns = (-(int)quarters) & 3;
							}
							float px = (float)(cellX << 4) + dx + 8.0f;
							float pz = (float)(cellZ << 4) + dz + 8.0f;
							{
								cS3DVector2 pos;
								pos.x = px;
								pos.y = pz;
								if (!terrain->CellHasWater(cellX, cellZ))
								{
									shadowID = landOverlays->AddShadowDecal(key, pos, 16.0f, turns * 0.25, flip);
									return;
								}
							}
							float qx = (float)(cellX << 4) + dx + 8.0f;
							float qz = (float)(cellZ << 4) + dz + 8.0f;
							{
								cS3DVector2 q;
								q.x = qx;
								q.y = qz;
								waterShadowID = waterOverlays->AddShadowDecal(key, q, 16.0f, turns * 0.25, flip);
							}
						}
					}
				}
			}
		}
	}
}
#pragma code_seg()
