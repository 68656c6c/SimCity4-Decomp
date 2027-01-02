// cSC4Vehicle::SetPath: puts the vehicle on a path of a network occupant and reports the change to the traffic network map.
#include <math.h>
#pragma intrinsic(sqrt)
#include "cISC4City.h"
#include "cSC4Vehicle.h"

extern const float DAT_00b0a0e8_0055D5A0;    // 1.0f
extern float DAT_00b22978_0055D5A0;          // fill value of an unset vector component

// The copy assignment of cRZAutoRefCount with the test for the same object, which the program has here (0x0055D5A0). The one in the shared header has no test.
inline void Assign(cRZAutoRefCount<cISC4PathInfo> &to, const cRZAutoRefCount<cISC4PathInfo> &from)
{
	if (&from != &to)
		to = from.p;
}

class cSoundPlayer_0055D5A0
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void Play(int sound);    // +0x14
	virtual void Stop(int sound);    // +0x18
};
cSoundPlayer_0055D5A0 *GetSoundPlayer_0055D5A0();      // 0x00602640

extern cISC4City *DAT_00b43cec_0055D5A0;

// cRZAutoRefCount::operator=(T *), called for `leader` and not expanded here
class cTrafficCounter_0055D5A0
{
public:
	void Set(int automaton);   // 0x005447B0
};

#pragma code_seg(".text$0055D5A0")
void cSC4Vehicle::SetPath(cISC4NetworkOccupant *newOccupant, uint32_t newPathKey, const cISC4PathInfo::tPathPoints *newPath, bool keepPosition)
{
	cRZAutoRefCount<cISC4PathInfo> info;
	cRZAutoRefCount<cISC4NetworkOccupant> oldOccupant(networkOccupant);
	uint32_t oldPathKey = GetPathKey();
	networkOccupant = newOccupant;
	if (newOccupant)
	{
		info = networkOccupant->GetPathInfo();
		if (info && !newPath)
			newPath = info->GetPath(newPathKey, 0);
	}
	if (newPath && info)
	{
		pathKey = newPathKey;
		Assign(pathInfo, info);
		path = newPath;
		cS3DVector3 newPosition(DAT_00b22978_0055D5A0);
		cS3DVector3 next(DAT_00b22978_0055D5A0);
		cS3DVector3 newDirection(DAT_00b22978_0055D5A0);
		pathPointIndex = 0;
		if (keepPosition)
			SetAutomataFlag(4, false);
		else
		{
			newPosition = (*newPath)[0];
			OffsetPathPoint(newPosition);
			next = (*path)[1];
			OffsetPathPoint(next);
			pathPosition = newPosition;
			cS3DVector3 step = next - newPosition;
			step *= DAT_00b0a0e8_0055D5A0 / step.Length();
			newDirection = step;
			newPosition = pathPosition - newDirection * radius * 0.5f;
			MoveTo(&newPosition, &newDirection);
		}
	}
	else
	{
		path = 0;
		pathInfo = 0;
		pathPointIndex = 0;
	}
	if (networkOccupant != oldOccupant)
	{
		cRZAutoRefCount<cIGZUnknown> before;
		cRZAutoRefCount<cIGZUnknown> now;
		if (networkOccupant && networkOccupant->HasNetworkFlag(0x80000))
			networkOccupant->QueryInterface(0x8a4bd52b, (void **)now.AsPPObj());
		if (oldOccupant && oldOccupant->HasNetworkFlag(0x80000))
			oldOccupant->QueryInterface(0x8a4bd52b, (void **)before.AsPPObj());
		if (now && !before)
		{
			SetOpacity(0.0f, 0.8f);
			if (FindState(0x10))
				GetSoundPlayer_0055D5A0()->Play(0xe);
		}
		else if (before)
		{
			SetOpacity(1.0f, 0.1f);
			if (FindState(0x10))
				GetSoundPlayer_0055D5A0()->Stop(0xe);
		}
	}
	cISC4TrafficNetworkMap *network = DAT_00b43cec_0055D5A0->GetTrafficNetwork();
	if (network)
	{
		if (oldOccupant)
			network->ExitNetwork(this, oldOccupant, oldPathKey);
		if (networkOccupant)
		{
			network->EnterNetwork(this, networkOccupant);
			if (GetDetectCollisions())
				reinterpret_cast<cTrafficCounter_0055D5A0 *>(&leader)->Set(reinterpret_cast<int>(FindLeader()));
		}
	}
}
#pragma code_seg()
