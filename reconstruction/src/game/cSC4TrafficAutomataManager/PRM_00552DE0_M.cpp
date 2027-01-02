#include "cSC4TrafficAutomataManager.h"
#include "cSC4TrafficAutomaton.h"

#pragma code_seg(".text$00552DE0")
// Sends the automata that were called, as many as there is room for. What is left gets another attempt a second later.
bool cSC4TrafficAutomataManager::UpdateResponseList(float elapsed)
{
	std::vector<tResponseAutomataInfo>::iterator it = responseAutomata.begin();
	while (it != responseAutomata.end())
	{
		if ((it->delay -= elapsed) <= 0.0f)
		{
			bool done = false;
			int32_t minDistance, maxDistance;
			if (it->isLocal)
			{
				minDistance = 0;
				maxDistance = 1;
			}
			else
			{
				minDistance = it->distance;
				maxDistance = minDistance + 2;
			}
			std::vector<cISC4NetworkOccupant *> roads;
			if (trafficNetwork->GetSurroundingRoads(roads, it->occupant, maxDistance, minDistance, 0xc49))
			{
				uint32_t count = it->count;
				for (uint32_t i = 0; i < count; i++)
				{
					if (roads.empty())
						break;
					cISC4NetworkOccupant *road = roads[random.RandomUint32Uniform(roads.size())];
					cISC4Automaton *automaton;
					if (it->isLocal)
						automaton = SpawnOccupantAutomaton(road, it->distance, it->group, it->flags, false, 0);
					else
					{
						tDispatchLocation to;
						to.occupant = it->occupant;
						to.type = 0;
						tDispatchLocation from;
						from.occupant = road->AsOccupant();
						from.type = 0;
						automaton = Dispatch(it->group, from, to, it->flags, 3, cGZPersistResourceKey(), 0);
					}
					if (automaton)
					{
						--it->count;
						if (road)
						{
							for (std::vector<cISC4NetworkOccupant *>::iterator used = roads.begin(); used != roads.end(); ++used)
							{
								if (*used == road)
								{
									road->Release();
									roads.erase(used);
									break;
								}
							}
						}
					}
				}
				if (!(it->count > 0))
					done = true;
				for (std::vector<cISC4NetworkOccupant *>::iterator road = roads.begin(); road != roads.end(); ++road)
					(*road)->Release();
				roads.clear();
				if (done)
					goto remove;
			}
			if (++it->attempts > 5)
			{
			remove:
				it->occupant->Release();
				responseAutomata.erase(it);
			}
			else
			{
				it->delay = 1000.0f;
				++it;
			}
		}
		else
			++it;
	}
	return true;
}
#pragma code_seg()
