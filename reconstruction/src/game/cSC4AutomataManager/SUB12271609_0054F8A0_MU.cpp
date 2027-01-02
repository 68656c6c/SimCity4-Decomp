#include "cSC4TrafficAutomataManager.h"
#include "cSC4TrafficAutomaton.h"

#pragma code_seg(".text$0054F8A0")
cSC4TrafficAutomaton *cSC4TrafficAutomataManager::SpawnOccupantAutomaton(cISC4NetworkOccupant *occupant, int32_t cellLifespan, uint32_t group, uint32_t flags, bool useLayer, int32_t pathType)
{
	uint32_t pathKey = 0;
	cSC4TrafficAutomaton *automaton = 0;
	if (occupant)
	{
		cISC4PathInfo *pathInfo = occupant->GetPathInfo();
		if (!pathInfo)
			return 0;
		if (!pathType)
			pathType = defaultPathType;
		pathInfo->GetRandomPathWildcard(pathType, 0xff, 0xff, &random, &pathKey, 0);
		const cISC4PathInfo::tPathPoints *path = pathInfo->GetPath(pathKey, 0);
		cS3DVector3 position(0.0f, 0.0f, 0.0f);
		if (path)
			position = path->front();
		cGZPersistResourceKey model;
		ChooseRandomModel(group, occupant, useLayer ? 7 : 0, model);
		if (!model.instance)
			return 0;
		if (group != 0x4002 && group != 0x4001)
		{
			model.type = 0;
			model.group = 0;
			model.instance = 0;
		}
		automaton = static_cast<cSC4TrafficAutomaton *>(CreateAutomaton(group, position, flags, model, 0, 0, 0));
		if (automaton)
		{
			// The RemoveAutomaton block stands twice; the binary holds one copy (0x54f9f2) that both tests jump to (0x54f9bc,
			// 0x54f9da), because cl merges them. Found by compiling: with one written copy (one block behind both tests, ||, a
			// flag, goto, do/while, switch, inline helpers) no form is exact, the nearest differs in 6 rows (cl for
			// cellLifespan at 0x54f9dc and the order of the pushes at 0x54f9f4).
			if (IsTrafficAutomaton(automaton))
			{
				automaton->SetPopulateLayer(7);
				if (!automaton->StartTrip(occupant, pathKey, false))
				{
					RemoveAutomaton(automaton, true);
					automaton = 0;
				}
				else
					automaton->cellLifespan = cellLifespan;
			}
			else
			{
				RemoveAutomaton(automaton, true);
				automaton = 0;
			}
		}
	}
	return automaton;
}
#pragma code_seg()
