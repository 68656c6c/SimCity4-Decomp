#include <algorithm>
#include <vector>
#include "cISC4Occupant.h"
#include "cSC4PoliceHelicopterDispatchSource.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006DFD20")
void cSC4PoliceHelicopterDispatchSource::DoOccupantInserted(cISC4Occupant *occupant)
{
	if (occupant->GetType() == 0x278128a0)
	{
		cISCPropertyHolder *properties = occupant->AsPropertyHolder();
		int32_t helicopters = 0;
		cSCPropertyHelp::GetPropertyValue(properties, 0xcc0b0705, helicopters);
		if (helicopters > 0)
		{
			uint32_t count = 0;
			occupant->AddRef();
			stations.push_back(occupant);
			GetDispatchesAtStation(occupant, 0, 0, &count);
			uint32_t flags = (1 << count) - 1;
			cSCPropertyHelp::SetPropertyValue(occupant->AsPropertyHolder(), 0xec0b0709, flags);

			// The call numbers that the other stations have, to find a gap that is large enough.
			std::vector<bool> isUsed;
			isUsed.resize(nextCallNumber, false);
			for (SC4OccupantList::iterator it = stations.begin(); it != stations.end(); ++it)
			{
				if (*it != occupant)
				{
					uint32_t otherBase, otherCount;
					GetDispatchesAtStation(*it, 0, &otherBase, &otherCount);
					for (uint32_t i = 0; i < otherCount; i++)
						isUsed[i + otherBase] = true;
				}
			}
			uint32_t baseCallNumber = 1;
			while (baseCallNumber < nextCallNumber)
			{
				uint32_t i;
				for (i = 0; i < count; i++)
				{
					if (isUsed[i + baseCallNumber])
						break;
				}
				if (i >= count)
					break;
				baseCallNumber += i + 1;
			}
			cSCPropertyHelp::SetPropertyValue(occupant->AsPropertyHolder(), 0xac0b070e, baseCallNumber);
			nextCallNumber = std::max(nextCallNumber, count + baseCallNumber);
		}
	}
}
#pragma code_seg()
