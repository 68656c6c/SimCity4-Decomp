#include "cSC4TrafficAutomataManager.h"
#include "cSC4TrafficAutomaton.h"

#pragma code_seg(".text$00552450")
// For the network occupant at the last step of the automaton's route: the midpoint of the path that is farthest from the automaton's
// dispatch destination.
bool cSC4TrafficAutomataManager::GetDispatchDestinationPoint(cSC4TrafficAutomaton *automaton, cS3DVector3 &position)
{
	bool found = false;
	// codegen-only: the route through a reference; known only from the bytes
	const std::deque<cSC4TrafficAutomaton::tRouteStep> &route = automaton->route;
	if (!route.empty())
	{
		cSC4TrafficAutomaton::tRouteStep step = route.back();
		cISC4NetworkOccupant *occupant = trafficNetwork->FindNetworkOccupant(step.x, step.z);
		if (occupant)
		{
			cISC4PathInfo *pathInfo = occupant->GetPathInfo();
			if (pathInfo)
			{
				int32_t pathType = GetPathTypeForLayer(automaton->GetPopulateLayer());
				found = pathInfo->GetDispatchDestination(pathType, automaton->GetDispatchDestination(), position, 0);
			}
		}
	}
	return found;
}
#pragma code_seg()
