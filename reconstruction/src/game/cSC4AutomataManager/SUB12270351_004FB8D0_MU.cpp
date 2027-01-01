// cSC4AircraftManager_004FB8D0: an occupant was removed from the city. Its aircraft goes with it, and so does its landing pad.
// Counterpart of HandleOccupantInserted (0x004FBFE0), which shares the types below.
#include <algorithm>
#include <list>
#include <map>
#include <math.h>
#include "cSC4Aircraft.h"

extern float DAT_00b21af8_004FB8D0;         // coordinate of a point that was not set yet
extern const float DAT_00a944a0_004FB8D0;   // largest difference between equal coordinates

class cISCPropertyHolder;
bool GetPropertyValue_004FB8D0(cISCPropertyHolder *holder, uint32_t property, uint8_t &value);   // 0x005FD3C0

struct cLandingPad_004FB8D0
{
	cLandingPad_004FB8D0() : position(DAT_00b21af8_004FB8D0, DAT_00b21af8_004FB8D0, DAT_00b21af8_004FB8D0) {}
	cS3DVector3 position;
	uint8_t kind;
};
// Expanded in the search 0x004FB2B0
inline bool operator==(const cLandingPad_004FB8D0 &a, const cLandingPad_004FB8D0 &b)
{
	return a.kind == b.kind && fabsf(a.position.x - b.position.x) < DAT_00a944a0_004FB8D0
		&& fabsf(a.position.y - b.position.y) < DAT_00a944a0_004FB8D0 && fabsf(a.position.z - b.position.z) < DAT_00a944a0_004FB8D0;
}

class cSC4AircraftManager_004FB8D0
{
public:
	virtual void vfn_0x00_004FB8D0();
	void HandleOccupantRemoved(cISC4Occupant *occupant);

	char pad_0x04[0xa84];
	std::map<cISC4Occupant *, cSC4Aircraft *> mAircraft;   // +0xa88
	std::list<cLandingPad_004FB8D0> mLandingPads;                   // +0xa94
};

#pragma code_seg(".text$004FB8D0")
void cSC4AircraftManager_004FB8D0::HandleOccupantRemoved(cISC4Occupant *occupant)
{
	std::map<cISC4Occupant *, cSC4Aircraft *>::iterator entry = mAircraft.find(occupant);
	if (entry != mAircraft.end())
	{
		cSC4Aircraft *aircraft = entry->second;
		aircraft->Remove(false);
		mAircraft.erase(entry);
		aircraft->Release();
		occupant->Release();
	}
	uint8_t landingPad = 0;
	GetPropertyValue_004FB8D0(occupant->AsPropertyHolder(), 0x8bfb1072, landingPad);
	if (landingPad > 0)
	{
		cLandingPad_004FB8D0 pad;
		occupant->GetPosition(reinterpret_cast<cS3DVector3 *>(&pad.position));
		pad.kind = landingPad;
		std::list<cLandingPad_004FB8D0>::iterator found = std::find(mLandingPads.begin(), mLandingPads.end(), pad);
		if (found != mLandingPads.end())
			mLandingPads.erase(found);
	}
}
#pragma code_seg()
