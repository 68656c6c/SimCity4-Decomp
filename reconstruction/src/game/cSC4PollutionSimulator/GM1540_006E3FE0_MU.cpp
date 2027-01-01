#include <algorithm>
#include "cIGZVariant.h"
#include "cISC4Occupant.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E3FE0")
// Shares what remains, at most the free capacity of the list, out evenly among its occupants; what one cannot take goes to the ones after it.
void cSC4PollutionSimulator::SetOccupantListUsedCapacity(tOccupantList &occupants, uint32_t capacityProperty, uint32_t usedProperty,
	uint32_t freeCapacity, uint32_t &remaining, uint32_t count)
{
	if (freeCapacity == 0 || count == 0)
		return;
	uint32_t share = std::min(remaining, freeCapacity) / count;
	tOccupantList::iterator end = occupants.end();
	for (tOccupantList::iterator it = occupants.begin(); remaining > 0 && it != end; ++it)
	{
		cISCPropertyHolder *holder = (*it)->AsPropertyHolder();
		--count;
		uint32_t capacity;
		if (GetCurrentCapacity(capacityProperty, *it, capacity))
		{
			const cISCProperty *property = holder->GetProperty(usedProperty);
			if (property)
			{
				cIGZVariant *value = const_cast<cIGZVariant *>(property->GetPropertyValue());
				uint32_t used = value->AsSint32();
				uint32_t available = capacity <= used ? 0 : capacity - used;
				uint32_t taken;
				if ((int32_t)share > (int32_t)available)
				{
					taken = available;
					if (count != 0)
						share = remaining / count;
				}
				else
					taken = share;
				remaining -= taken;
				value->SetValSint32(taken + used);
			}
		}
	}
}
#pragma code_seg()
