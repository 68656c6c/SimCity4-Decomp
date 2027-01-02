#include "cSC4TrafficAutomataManager.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"

#pragma code_seg(".text$0054DD50")
void cSC4TrafficAutomataManager::ChooseRandomModel(uint32_t group, cISC4NetworkOccupant *occupant, int32_t layer, cGZPersistResourceKey &key)
{
	SC4Rect<int32_t> cells;
	occupant->AsOccupant()->GetBoundingCityCells(cells);
	tExemplarData *exemplar = ChooseRandomExemplar(group, layer, cells.left, cells.top);
	if (exemplar)
		key = exemplar->modelKey;
}
#pragma code_seg()
