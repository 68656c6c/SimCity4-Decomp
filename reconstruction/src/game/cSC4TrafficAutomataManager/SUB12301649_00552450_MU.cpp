// cSC4TrafficAutomataManager::GetDispatchDestinationPoint (vtable slot +0x168): for the network occupant at the last step of the
// automaton's route, the midpoint of the path that is farthest from the automaton's dispatch destination.
#include "cSC4TrafficAutomaton.h"

#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

class cSC4TrafficAutomataManager_00552450
{
public:
	V64 V4 V4 V1
	virtual int GetPathTypeForLayer(int layer) const;                 // +0x124

	bool GetDispatchDestinationPoint(cSC4TrafficAutomaton *automaton, cS3DVector3 &position);   // virtual in the program

	char pad_0x004[0xa7c - 4];
	cISC4TrafficNetworkMap *networkMap;                               // +0xa7c
};

#pragma code_seg(".text$00552450")
bool cSC4TrafficAutomataManager_00552450::GetDispatchDestinationPoint(cSC4TrafficAutomaton *automaton, cS3DVector3 &position)
{
	bool found = false;
	// codegen-only: the route through a reference; known only from the bytes
	const std::deque<cSC4TrafficAutomaton::tRouteStep> &route = automaton->route;
	if (!route.empty())
	{
		cSC4TrafficAutomaton::tRouteStep step = route.back();
		cISC4NetworkOccupant *occupant = networkMap->FindNetworkOccupant(step.x, step.z);
		if (occupant)
		{
			cISC4PathInfo *pathInfo = occupant->GetPathInfo();
			if (pathInfo)
			{
				int pathType = GetPathTypeForLayer(automaton->GetPopulateLayer());
				found = pathInfo->GetDispatchDestination(pathType, automaton->GetDispatchDestination(), position, 0);
			}
		}
	}
	return found;
}
#pragma code_seg()
