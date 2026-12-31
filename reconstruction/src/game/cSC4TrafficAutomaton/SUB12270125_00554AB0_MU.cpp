// cSC4TrafficAutomaton_00554AB0::BeginRoute: puts the automaton at the start of the first tile of its route, on a path that leaves
// towards the second tile.
#include <math.h>
#include <deque>
#include <vector>
#pragma intrinsic(sqrt)
#include "cS3DVector3.h"
#include "cISC4City.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4TrafficNetworkMap.h"
#include "cISC4PathInfo.h"

extern const float DAT_00b0a07c_00554AB0;    // 1.0f
extern float DAT_00b2293c_00554AB0;          // fill value of an unset vector component


#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

class cRZRandomSuper;
extern cRZRandomSuper DAT_00b21d78_00554AB0;    // default random generator

class cSC4TrafficAutomaton_00554AB0;
extern cISC4City *DAT_00b43cec_00554AB0;
class cISC4TrafficManager_00554AB0
{
public:
	V64 V4
	virtual int GetTravelType(cSC4TrafficAutomaton_00554AB0 *automaton);                 // +0x110
};
struct tRouteStep_00554AB0
{
	unsigned char x;
	unsigned char z;
	unsigned char network;
};
typedef std::deque<tRouteStep_00554AB0> cRoute_00554AB0;

class cSC4TrafficAutomaton_00554AB0
{
public:
	V16
	virtual void MoveTo(const cS3DVector3 &position, const cS3DVector3 &direction);   // +0x40
	V4 V4 V4 V1
	virtual void SetAutomataFlag_00554AB0(int flag, bool on);                                    // +0x78
	V1 V16 V16 V16 V4 V4 V1 V1
	virtual void vfn_0x168_00554AB0(int);
	V16 V16 V4 V4 V1
	virtual void SetPath(cISC4NetworkOccupant *occupant, unsigned int pathKey, const cISC4PathInfo::tPathPoints *path, bool keepPosition);   // +0x210
	V16 V16 V4 V4 V1
	virtual cISC4TrafficManager_00554AB0 *GetTrafficAutomataManager_00554AB0();                           // +0x2b8

	void ClearLookahead_00554AB0();                                                      // 0x00554640
	bool BeginRoute(bool resume);

	char pad_0x004[0x22c - 4];
	cRoute_00554AB0 route;                       // +0x22c
};

#pragma code_seg(".text$00554AB0")
inline unsigned char GetEdge_00554AB0(int cellX, int cellZ, const tRouteStep_00554AB0 &step)
{
	unsigned char edge;
	int stepZ = step.z - cellZ;
	if (stepZ < 0)
		edge = 1;
	else if (stepZ > 0)
		edge = 3;
	else
		edge = step.x - cellX < 0 ? 0 : 2;
	return edge;
}
bool cSC4TrafficAutomaton_00554AB0::BeginRoute(bool resume)
{
	cISC4TrafficNetworkMap *automataManager = DAT_00b43cec_00554AB0->GetTrafficNetwork();
	cISC4TrafficManager_00554AB0 *trafficManager = GetTrafficAutomataManager_00554AB0();
	if (!trafficManager)
		return false;
	ClearLookahead_00554AB0();
	vfn_0x168_00554AB0(1);
	SetAutomataFlag_00554AB0(0x2000, false);
	if (resume)
		return true;
	unsigned int pathKey;
	cS3DVector3 position(DAT_00b2293c_00554AB0);
	cS3DVector3 direction(DAT_00b2293c_00554AB0);
	unsigned char exitEdge = 0xff;
	tRouteStep_00554AB0 step = route.front();
	int cellX = step.x;
	int cellZ = step.z;
	route.pop_front();
	if (!route.empty())
	{
		step = route.front();
		exitEdge = GetEdge_00554AB0(cellX, cellZ, step);
	}
	cISC4TrafficNetworkMap::TileInfo *cell = automataManager->SafeGetTileInfoAtCell(cellX, cellZ);
	for (;;)
	{
		if (!cell)
			return false;
		cISC4NetworkOccupant *occupant = cell->occupant;
		if (occupant)
		{
			cISC4PathInfo *pathInfo = occupant->GetPathInfo();
			if (pathInfo)
			{
				const cISC4PathInfo::tPathPoints *path = pathInfo->GetRandomPathWildcard(trafficManager->GetTravelType(this), 0xff, exitEdge, &DAT_00b21d78_00554AB0, &pathKey, 0);
				if (path)
				{
					SetPath(occupant, pathKey, path, true);
					cS3DVector3 delta = path->back() - path->front();
					float length = delta.Length();
					if (length > 1e-05f)
					{
						float scale = DAT_00b0a07c_00554AB0 / length;
						direction.x = delta.x * scale;
						direction.y = delta.y * scale;
						direction.z = delta.z * scale;
					}
					else
						direction = cS3DVector3(0.0f, 0.0f, 1.0f);
					if (route.empty())
					{
						pathInfo->GetPathMidpoint(path, position);
						SetAutomataFlag_00554AB0(4, true);
					}
					else
						position = path->front();
					MoveTo(position, direction);
					return true;
				}
			}
		}
		cell = cell->next;
	}
}
#pragma code_seg()
// @place 00551F70 ?pop_front@?$deque@UtRouteStep_00554AB0@@V?$allocator@UtRouteStep_00554AB0@@@_STL@@@_STL@@QAEXXZ
