#include "cSC4TrafficAutomataManager.h"
#include "cSC4TrafficAutomaton.h"

extern float DAT_00b21d00;   // automata for each crime, before crimeDensity and the clock multiplier
extern float DAT_00b2293c;

#pragma code_seg(".text$0054FA10")
bool cSC4TrafficAutomataManager::PopulateNetworkOccupantForCrimeLayer(cISC4NetworkOccupant *occupant, cISC4TrafficNetworkMap::TileInfo *tile, float multiplier, uint32_t crimeCount, uint32_t crimeType)
{
	bool populated = false;
	SC4Rect<int32_t> cells;
	occupant->AsOccupant()->GetBoundingCityCells(cells);
	float wanted = crimeCount * crimeDensity * DAT_00b21d00 * multiplier;
	float count = 0.0f;
	for (std::list<cSC4TrafficAutomaton *>::iterator it = tile->automata.begin(); it != tile->automata.end(); ++it)
	{
		cSC4TrafficAutomaton *automaton = *it;
		if (automaton->populateLayer == 8)
		{
			count += 1.0f;
			if (count > wanted + 1.0f)
				automaton->Remove(false);
		}
	}
	if (count < wanted)
	{
		cISC4PathInfo *pathInfo = occupant->GetPathInfo();
		if (pathInfo)
		{
			uint32_t pathKey;
			const cISC4PathInfo::tPathPoints *path = pathInfo->GetRandomPathWildcard(defaultPathType, 0xff, 0xff, &random, &pathKey, 0);
			if (path)
			{
				cS3DVector3 position(DAT_00b2293c, DAT_00b2293c, DAT_00b2293c);
				pathInfo->GetRandomPathPoint(pathKey, position);
				tExemplarData *exemplar = ChooseExemplarByCrimeType(defaultGroup, crimeType, 8);
				if (!exemplar)
					exemplar = ChooseExemplarByCrimeType(defaultGroup, 1, 8);
				if (exemplar)
				{
					cSC4TrafficAutomaton *automaton = static_cast<cSC4TrafficAutomaton *>(CreateAutomaton(0x4102, position, 2, exemplar->modelKey, 0, 0, 0));
					if (automaton && IsTrafficAutomaton(automaton))
					{
						automaton->SetPopulateLayer(8);
						automaton->SetPath(occupant, pathKey, path, true);
						populated = true;
					}
				}
			}
		}
	}
	return populated;
}
#pragma code_seg()
