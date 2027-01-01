// cSC4TrafficAutomaton::SnapToPath: puts the automaton on the nearest path of the network tile below it.
#include <math.h>
#include "cISC4City.h"
#include "cSC4TrafficAutomaton.h"
#pragma intrinsic(fabs, sqrt)

extern const float DAT_00b0a07c_00550B60;    // 1.0f
extern float DAT_00b2293c_00550B60;          // fill value of an unset vector component

__forceinline float Length(const cS3DVector3 &vector)
{ return (float)sqrt(vector.LengthSquared()); }

__forceinline void Normalize(cS3DVector3 &vector)
{ vector *= DAT_00b0a07c_00550B60 / Length(vector); }

__forceinline bool IsNear(const cS3DVector3 &vector, const cS3DVector3 &o)
{
	return fabsf(vector.x - o.x) < 0.0001f && fabsf(vector.y - o.y) < 0.0001f && fabsf(vector.z - o.z) < 0.0001f;
}

extern const cS3DVector3 DAT_00b09a04_00550B60;    // marks a vector that is not valid

#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

extern cISC4City *DAT_00b43cec_00550B60;
class cSC4TrafficAutomataManager
{
public:
	V64 V4
	virtual int32_t GetDefaultPathType(cSC4TrafficAutomaton *automaton);                 // +0x110
};

#pragma code_seg(".text$00550B60")
bool cSC4TrafficAutomaton::SnapToPath()
{
	if (IsNear(position, DAT_00b09a04_00550B60))
		return false;
	cISC4TrafficNetworkMap *network = DAT_00b43cec_00550B60->GetTrafficNetwork();
	cSC4TrafficAutomataManager *trafficManager = GetTrafficAutomataManager();
	cS3DVector3 newPosition(DAT_00b2293c_00550B60);
	cS3DVector3 newDirection(DAT_00b2293c_00550B60);
	int cellX, cellZ;
	DAT_00b43cec_00550B60->PositionToCell(position.x, position.z, cellX, cellZ);
	cISC4NetworkOccupant *occupant = network->FindNetworkOccupant(cellX, cellZ);
	if (!occupant)
		return false;
	cISC4PathInfo *tilePathInfo = occupant->GetPathInfo();
	if (!tilePathInfo)
		return false;
	int32_t pathType = trafficManager->GetDefaultPathType(this);
	unsigned char edge = 0xff;
	if (GetChaseVector(attraction))
	{
		Normalize(attraction);
		GetEdgeFromVector(occupant, attraction, edge, true);
	}
	else if (!CheckAutomataFlag(0x4000) && attractionController && Length(attraction) > 1e-05f)
	{
		Normalize(attraction);
		GetEdgeFromVector(occupant, attraction, edge, true);
	}
	unsigned int newPathKey;
	const cISC4PathInfo::tPathPoints *newPath = tilePathInfo->GetBestPath(pathType, 0xff, edge, position, &newPathKey, 0);
	if (!newPath)
		return false;
	SetPath(occupant, newPathKey, newPath, true);
	newPosition = position;
	pathPointIndex = tilePathInfo->SnapPointToPath(newPosition, newPath);
	if (pathPointIndex < 0)
		pathPointIndex = 0;
	if (newPath->size() > 1)
	{
		newDirection = (*newPath)[1] - (*newPath)[0];
		if (Length(newDirection) < 1e-05f)
		{
			newDirection = newPath->back() - (*newPath)[0];
			if (Length(newDirection) < 1e-05f)
				newDirection = direction;
		}
		Normalize(newDirection);
	}
	else
		newDirection = direction;
	MoveTo(&newPosition, &newDirection);
	return true;
}
#pragma code_seg()
