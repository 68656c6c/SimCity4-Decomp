#include <map>
#include <vector>
#include "cISC4TrafficNetworkMap.h"
#include "cSC4AutomataManager.h"
typedef std::vector<uint32_t> IndexVector_0050BE90;
typedef std::map<uint32_t, IndexVector_0050BE90> GroupMap_0050BE90;
#pragma code_seg(".text$0050BE90")
cISC4AutomataManager::tExemplarData *cSC4AutomataManager::ChooseRandomExemplar(uint32_t group, int32_t layer, int32_t x, int32_t z)
{
	tExemplarData *chosen = 0;
	bool hasCell = x >= -1 && z >= -1;
	bool hasLayer = layer != 0;
	IndexVector_0050BE90 matching;
	unsigned key = group ? group : defaultGroup;
	GroupMap_0050BE90::iterator it = exemplarDataMap.find(key);
	if (it != exemplarDataMap.end())
	{
		IndexVector_0050BE90 *indices = &(*it).second;
		if (hasCell)
		{
			unsigned zoneMask, wealthMask, purposeMask;
			cISC4TrafficNetworkMap::TileInfo *cell = trafficNetwork->SafeGetTileInfoAtCell(x, z);
			if (cell)
			{
				zoneMask = cell->zoneMask;
				wealthMask = cell->wealthMask;
				purposeMask = cell->purposeMask;
			}
			else
				purposeMask = wealthMask = zoneMask = 0xffffffff;
			if (zoneMask && wealthMask && purposeMask)
			{
				for (IndexVector_0050BE90::iterator current = indices->begin(); current != indices->end(); ++current)
				{
					unsigned index = *current;
					tExemplarData &exemplar = exemplarData[index];
					if ((purposeMask & exemplar.typeMask) && (exemplar.networkMask & zoneMask) && (exemplar.rotationMask & wealthMask))
						matching.push_back(index);
				}
				indices = &matching;
			}
		}
		if (hasLayer)
		{
			unsigned layerMask = 1 << layer;
			if (indices == &matching)
			{
				for (IndexVector_0050BE90::iterator current = indices->begin(); current != indices->end(); )
				{
					if (!(exemplarData[*current].layerMask & layerMask))
						current = indices->erase(current);
					else
						++current;
				}
			}
			else
			{
				for (IndexVector_0050BE90::iterator current = indices->begin(); current != indices->end(); ++current)
				{
					unsigned index = *current;
					if (exemplarData[index].layerMask & layerMask)
						matching.push_back(index);
				}
				indices = &matching;
			}
		}
		if (!indices->empty())
			chosen = &exemplarData[(*indices)[random.RandomUint32Uniform(indices->size())]];
		return chosen;
	}
	return 0;
}
#pragma code_seg()
#pragma code_seg()
