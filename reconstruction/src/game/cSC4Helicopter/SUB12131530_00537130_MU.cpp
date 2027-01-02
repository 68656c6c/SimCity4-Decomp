#include "cISC4EffectsManager.h"
#include "cISTETerrain.h"
#include "cSC4Helicopter.h"

class cISC4EffectMaps                                                // only the slot that is used here
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual float GetBuildingAltitude(bool isPosition, float x, float z);   // +0x18, name is ours
};
extern cISC4EffectsManager *g_hmgr_00537130;
extern cISTETerrain *g_hterr_00537130;
template <class T> __forceinline const T &Max_00537130(const T &a, const T &b) { return a < b ? b : a; }
const float kMaxDrop = 50.0f;

// Height of the ground or of the highest building there.
__forceinline float GetTop_00537130(const cSC4Helicopter &helicopter, cISTETerrain *terrain, cISC4EffectMaps *maps, cS3DVector3 &place)
{
	bool inBounds = terrain->LocationIsInBounds(place.x, place.z);
	float altitude = helicopter.GetAltitude(place);
	float height = inBounds ? maps->GetBuildingAltitude(true, place.x, place.z) : altitude;
	return Max_00537130(height, altitude);
}

#pragma code_seg(".text$00537130")
void cSC4Helicopter::AI_ControlLiftOverBuildings(float elapsed)
{
	cISTETerrain *terrain = g_hterr_00537130;
	cISC4EffectMaps *maps = g_hmgr_00537130->GetEffectMaps();
	cS3DVector3 place = position;
	float altitude = GetTop_00537130(*this, terrain, maps, place);
	place += heliData->movement.velocity * 0.3f;   // in a second
	altitude = Max_00537130(altitude, GetTop_00537130(*this, terrain, maps, place));
	if (altitude < takeOffPosition.y)
		altitude = takeOffPosition.y;
	altitude += 20.0f;
	if (position.y > altitude)
	{
		float drop = position.y - altitude;
		altitude -= *(drop < 50.0f ? &drop : &kMaxDrop);
	}
	AI_ControlHover(altitude, elapsed);
}
#pragma code_seg()
