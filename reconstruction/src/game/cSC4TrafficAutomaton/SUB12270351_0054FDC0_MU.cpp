// cSC4TrafficAutomaton::DoPathTick (slot +0x204): one step along the path. Returns false when the automaton gave up
// (its removal state was set) because it could not move on.
#include <math.h>
#include "cISC4City.h"
#include "cSC4TrafficAutomaton.h"

extern float DAT_00b2293c_0054FDC0;          // fill value of an unset vector component

template <class T> inline T Clamp_0054FDC0(T value, T low, T high) { return value < low ? low : (value > high ? high : value); }
inline float HorizontalDistance_0054FDC0(const cS3DVector3 &a, const cS3DVector3 &b)
{
	float dx = a.x - b.x;
	float dz = a.z - b.z;
	return (float)sqrt(dz * dz + dx * dx);
}

extern cISC4City *DAT_00b43cec_0054FDC0;

#pragma code_seg(".text$0054FDC0")
bool cSC4TrafficAutomaton::DoPathTick(float elapsed)
{
	bool result = true;
	cS3DVector3 newDirection(DAT_00b2293c_0054FDC0);
	DAT_00b43cec_0054FDC0->GetTrafficNetwork();
	GetTrafficAutomataManager();
	float currentSpeed = GetCurrentSpeed();
	float distance = GetSpeedModifier() * currentSpeed * elapsed;
	if (GetSpecialRouteFlag() && route.empty() && lookahead.empty() && CheckAutomataFlag(0x20))
	{
		HandleReachedRouteDestination();
		return true;
	}

	UpdateCollision();
	float safeDistance = GetSafeDistance();
	if (leader && safeDistance < 16.0f)
		SetSpeed(leader->GetCurrentSpeed(), 0.5f);
	if (!(distance < safeDistance))
		distance = safeDistance;
	if (distance > 0.0f)
	{
		if (!InterpolateAlongPath(distance, position, destination, 0, 0, 0))
		{
			SetAutomataFlag(4, true);
			SendCallbackMessage(4, 0);
		}
		destination.x = Clamp_0054FDC0(destination.x, 0.0f, DAT_00b43cec_0054FDC0->SizeX() - 0.5f);
		destination.z = Clamp_0054FDC0(destination.z, 0.0f, DAT_00b43cec_0054FDC0->SizeZ() - 0.5f);
		if (HorizontalDistance_0054FDC0(destination, position) > 0.001f)
		{
			SetAutomataFlag(0x20, false);
			if (!pathInfo->UseElevation())
				destination.y = networkOccupant->GetAltitude(destination.x, destination.z);
			UpdateOrientation(destination, &newDirection.x);
			MoveTo(&destination, &newDirection);
		}
		else
		{
			MoveTo(&destination, 0);
			SetAutomataFlag(0x20, true);
		}
	}
	else
	{
		SetAutomataFlag(0x20, true);
		if (-GetRadius() > distance && !CheckAutomataFlag(0x40))
		{
			Remove(false);
			result = false;
		}
	}
	return result;
}
#pragma code_seg()
