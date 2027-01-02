#include "cISC4FloraOccupant.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISTETerrain.h"
#include "cSC4FloraSimulator.h"
#include "cSC4StaticFloraData.h"
#include "SC4Point.h"

#pragma code_seg(".text$006B2CB0")
void cSC4FloraSimulator::DoMonthlySimulation()
{
	if (!isFloraEnabled)
		return;
	uint32_t tractsLeft = tractsPerMonth;
	SC4OccupantList occupants;
	while (tractsLeft)
	{
		SC4Point<int32_t> first;
		if (tractIterator.GetNext(&first.x, &first.y))
		{
			first.x *= 2;
			first.y *= 2;
			SC4Point<int32_t> last;
			last.x = first.x + 1;
			last.y = first.y + 1;
			occupantManager->GetOccupantsByStandardCityCells(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), &first, &last, 0x74758926, -1);
			if (!occupants.empty())
			{
				for (SC4OccupantList::iterator it = occupants.begin(); it != occupants.end(); ++it)
				{
					cISC4Occupant *occupant = *it;
					if (occupant->IsFlagSet(1))
					{
						cISC4FloraOccupant *flora;
						if (occupant->QueryInterface(0xc83dd057, (void **)&flora))
						{
							SimulateExistingFloraOccupant(flora);
							flora->Release();
						}
					}
					occupant->Release();
				}
				occupants.clear();
			}
			tractsLeft--;
		}
		else
			tractIterator.Reset(true);
	}
	if (isSimulationEnabled && terrain && terrain->IsInitialized())
	{
		uint32_t seedsLeft = seedsPerMonth;
		while (seedsLeft)
		{
			seedsLeft--;
			uint32_t type = mFloraTypeArray[random.RandomUint32Uniform(mFloraTypeArray.size())];
			std::map<uint32_t, cSC4StaticFloraData *>::iterator it = mFloraDataMap.find(type);
			cSC4StaticFloraData *data = it != mFloraDataMap.end() ? it->second : 0;
			if (data->flags & 1)
			{
				seedsLeft++;
				continue;
			}
			float x = (float)random.RandomUint32Uniform((uint32_t)citySizeX);
			float z = (float)random.RandomUint32Uniform((uint32_t)citySizeZ);
			DropSeed(type, x, z);
		}
	}
}
#pragma code_seg()
