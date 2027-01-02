#include "cSC4TrafficAutomataManager.h"
#include "cSC4TrafficAutomaton.h"

extern float DAT_00b21c84;      // time in which an automaton becomes visible
extern int32_t DAT_00b21bd4;    // shortest and longest way of a pedestrian, in cells
extern int32_t DAT_00b21bd8;
extern uint32_t DAT_00b21d14;   // passengers of a train car
extern uint8_t DAT_00b21d06;    // fewest and most cars of a train of the groups 0x4216 (freight), 0x4230 and 0x4233
extern uint8_t DAT_00b21d07;
extern uint8_t DAT_00b21d08;    // and of the other trains
extern uint8_t DAT_00b21d09;

// cSC4Train has no shared header: the slots up to the one that is called here
class cSC4Train : public cSC4TrafficAutomaton
{
public:
	virtual void vfn_0x2c0();
	virtual void vfn_0x2c4();
	virtual void vfn_0x2c8();
	virtual void vfn_0x2cc();
	virtual void vfn_0x2d0();
	virtual void vfn_0x2d4();
	virtual void vfn_0x2d8();
	virtual void vfn_0x2dc();
	virtual void vfn_0x2e0();
	virtual void vfn_0x2e4();
	virtual void vfn_0x2e8();
	virtual void vfn_0x2ec();
	virtual void vfn_0x2f0();
	virtual void vfn_0x2f4();
	virtual void vfn_0x2f8();
	virtual void vfn_0x2fc();
	virtual void vfn_0x300();
	virtual void vfn_0x304();
	virtual void vfn_0x308();
	virtual void SetDesiredNumCars(uint8_t count);   // 0x005577F0   slot 195
};

#pragma code_seg(".text$0054EF00")
__forceinline int32_t FloorToInt(float value)
{
	float shifted = (value - 0.5f) + 12582912.0f;
	int32_t result = *reinterpret_cast<int32_t *>(&shifted) - 0x4b400000;
	int32_t next = result + 1;
	if (value == (float)next)
		result = next;
	return result;
}

// Adds the time to the count of the way from one side to the other, and makes an automaton there when it is time for one.
bool cSC4TrafficAutomataManager::MaybeSpawnAutomaton(cISC4NetworkOccupant *occupant, cISC4TrafficNetworkMap::TileInfo *tile, int32_t layer, float elapsed, uint8_t entryEdge, uint8_t exitEdge, double autosPerSecond, float density)
{
	cISC4PathInfo *pathInfo = occupant->GetPathInfo();
	uint8_t lane = 0;
	bool spawned = false;
	if (!pathInfo)
		return false;
	int32_t pathType = GetPathTypeForLayer(layer);
	uint32_t group = GetAutomataGroupForLayer(layer);
	if (!occupant->PathConnectionExists(pathType, entryEdge, exitEdge))
	{
		uint8_t opposite = (uint8_t)((exitEdge + 2) % 4);
		if (occupant->PathConnectionExists(pathType, opposite, exitEdge))
			entryEdge = opposite;
		else
		{
			for (entryEdge = 0; entryEdge < 4; entryEdge++)
			{
				if (entryEdge != exitEdge && occupant->PathConnectionExists(pathType, entryEdge, exitEdge))
					break;
			}
			if (entryEdge == 4)
			{
				if (!pathInfo->GetPath((pathType << 24) | exitEdge | 0xff00, 0))
					return false;
				entryEdge = 0xff;
			}
		}
	}
	uint8_t laneCount = (uint8_t)pathInfo->GetLaneCount(pathType, entryEdge, exitEdge);
	if (laneCount > 1)
		lane = (uint8_t)random.RandomUint32Uniform(laneCount);
	else if (!laneCount)
		return false;
	uint32_t pathKey = (((((pathType << 8) | lane) << 8) | entryEdge) << 8) | exitEdge;
	float *waited = reinterpret_cast<float *>(trafficNetwork->GetLaneTick(occupant, layer, pathType, entryEdge, exitEdge));
	*waited += elapsed;
	if (*trafficNetwork->GetAutomataCount(occupant, layer, pathKey) == 0)
	{
		if (!(*waited >= 1000.0 / autosPerSecond))
			spawned = false;
		else
		{
			spawned = true;
			SC4Rect<int32_t> cells;
			if (layer == 6 || layer == 4 || layer == 5 || layer == 9 || layer == 10)
			{
				// no train when there is another one nearby
				occupant->AsOccupant()->GetBoundingCityCells(cells);
				for (int32_t x = cells.left - 2; x <= cells.right + 2; x++)
				{
					for (int32_t z = cells.top - 2; z <= cells.bottom + 2; z++)
					{
						for (cISC4TrafficNetworkMap::TileInfo *near = trafficNetwork->SafeGetTileInfoAtCell(x, z); near; near = near->next)
						{
							for (std::list<cSC4TrafficAutomaton *>::iterator it = near->automata.begin(); it != near->automata.end(); ++it)
							{
								if ((*it)->IsTrain())
									return false;
							}
						}
					}
				}
			}
			cS3DVector3 position;
			position.x = 0.0f;
			position.y = 0.0f;
			position.z = 0.0f;
			pathInfo = occupant->GetPathInfo();
			if (pathInfo)
			{
				const cISC4PathInfo::tPathPoints *path = pathInfo->GetPath(pathKey, 0);
				if (path)
					position = path->front();
			}
			cGZPersistResourceKey model;
			occupant->AsOccupant()->GetBoundingCityCells(cells);
			tExemplarData *exemplar = ChooseRandomExemplar(group, layer, cells.left, cells.top);
			if (exemplar)
				model = exemplar->modelKey;
			if (!model.instance)
				return false;
			cSC4TrafficAutomaton *automaton = static_cast<cSC4TrafficAutomaton *>(CreateAutomaton(group, position, 2, model, 0, 0, 0));
			if (automaton)
			{
				automaton->SetPopulateLayer(layer);
				if (!automaton->StartTrip(occupant, pathKey, false))
				{
					RemoveAutomaton(automaton, true);
					spawned = false;
				}
				else
				{
					automaton->SetOpacity(0.0f, 0.0f);
					automaton->SetOpacity(1.0f, DAT_00b21c84);
					if (layer == 7 || layer == 8)
						automaton->cellLifespan = (uint8_t)random.RandomSint32RangeUniform(DAT_00b21bd4, DAT_00b21bd8);
					if (IsTrainGroup(group))
					{
						uint32_t wanted = FloorToInt(density / (float)DAT_00b21d14);
						uint32_t count = wanted;
						if (group != 0x4216 && group != 0x4230 && group != 0x4233)
						{
							if (wanted < DAT_00b21d08)
								count = DAT_00b21d08;
							else if (wanted > DAT_00b21d09)
								count = DAT_00b21d09;
						}
						else
						{
							if (wanted < DAT_00b21d06)
								count = DAT_00b21d06;
							else if (wanted > DAT_00b21d07)
								count = DAT_00b21d07;
						}
						static_cast<cSC4Train *>(automaton)->SetDesiredNumCars(count);
					}
				}
			}
		}
	}
	return spawned;
}
#pragma code_seg()
