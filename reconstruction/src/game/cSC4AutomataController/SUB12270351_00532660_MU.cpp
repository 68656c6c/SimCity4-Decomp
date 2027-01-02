#include <float.h>
#include <vector>
#include <deque>
#include "cS3DVector3.h"
#include "cS3DVector2.h"
#include "cISC4City.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4PathFinder.h"
#include "cISC4TrafficSimulator.h"
#include "cISC4TrafficNetworkMap.h"

typedef std::deque<cISC4PathFinder::RouteData> PathSteps_00532660;
float GetDistance_00532660(const cS3DVector2 &a, const cS3DVector2 &b);   // 0x5D6FC0
extern cISC4TrafficNetworkMap *gTrafficNetwork_00532660;      // 0xB43D54
extern cISC4City *gCity_00532660;                          // 0xB43CEC
extern cISC4TrafficSimulator *gTrafficSimulator_00532660;  // 0xB43DA8
extern uint8_t gRoadNetworkType_00532660;                  // 0xB21CB8
struct cSC4AutomataController_00532660
{
	char pad_0x000[0x22c];
	PathSteps_00532660 steps;                              // +0x22c
	void AppendPathToCell(int cellX, int cellZ, const cS3DVector3 &position);
};
#pragma code_seg(".text$00532660")
void cSC4AutomataController_00532660::AppendPathToCell(int cellX, int cellZ, const cS3DVector3 &position)
{
	cISC4TrafficNetworkMap *networkManager = gTrafficNetwork_00532660;
	cISC4City *city = gCity_00532660;
	float positionZ = position.z;
	float positionX = position.x;
	std::vector<cISC4NetworkOccupant *> occupants;
	int startX, startZ;
	city->PositionToCell(positionX, positionZ, startX, startZ);
	SC4Rect<int32_t> target;
	target.left = target.right = cellX;
	target.top = target.bottom = cellZ;
	SC4Rect<int32_t> cells;
	cells.left = cells.right = startX;
	cells.top = cells.bottom = startZ;
	if (networkManager->GetSurroundingRoads(occupants, cells, gRoadNetworkType_00532660, 0, 0x1c49))
	{
		cISC4PathFinder *finder = 0;
		gTrafficSimulator_00532660->CreatePathFinder(&finder);
		PathSteps_00532660 found;
		PathSteps_00532660 best;
		finder->SetStartRect(target);
		finder->SetTravelTypeFlag(2, true);
		finder->SetTrafficDensity(0);
		finder->SetFlag(cISC4PathFinder::kTripUnlimited);
		finder->SetFlag(cISC4PathFinder::kTripGoesNearest);
		finder->SetTripDestinationFilter(cISC4PathFinder::kDestinationRect);
		finder->SetRouteInfo(&found);
		cS3DVector2 start;
		start.x = (float)startX;
		start.y = (float)startZ;
		uint32_t count = occupants.size();
		float bestDistance = FLT_MAX;
		bool isFound = false;
		for (uint32_t i = 0; i < count; i++)
		{
			uint32_t occupantX, occupantZ;
			occupants[i]->GetOccupiedCell(occupantX, occupantZ);
			cS3DVector2 end;
			end.x = (float)occupantX;
			end.y = (float)occupantZ;
			float distance = GetDistance_00532660(start, end);
			if (distance < bestDistance)
			{
				found.clear();
				finder->SetEndRect(SC4Rect<int32_t>(occupantX, occupantZ, occupantX, occupantZ));
				if (finder->FindPath() == cISC4PathFinder::kPathFound)
				{
					bestDistance = distance;
					best = found;
					isFound = true;
				}
			}
		}
		if (isFound)
			steps.insert(steps.end(), best.begin(), best.end());
	}
}
#pragma code_seg()
