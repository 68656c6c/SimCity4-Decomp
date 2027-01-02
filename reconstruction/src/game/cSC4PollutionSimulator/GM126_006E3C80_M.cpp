#include "cIGZVariant.h"
#include "cISC4Occupant.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E3C80")
// At the end of a month: keeps what the occupants took in the month and starts again at 0.
void cSC4PollutionSimulator::ResetOccupantListCapacityUsedProperty(tOccupantList &occupants, uint32_t usedProperty, uint32_t lastUsedProperty)
{
	tOccupantList::iterator end = occupants.end();
	for (tOccupantList::iterator it = occupants.begin(); it != end; ++it)
	{
		cISCPropertyHolder *holder = (*it)->AsPropertyHolder();
		const cISCProperty *property = holder->GetProperty(usedProperty);
		if (property)
		{
			cIGZVariant *used = const_cast<cIGZVariant *>(property->GetPropertyValue());
			const cISCProperty *lastProperty = holder->GetProperty(lastUsedProperty);
			if (lastProperty)
			{
				cIGZVariant *lastUsed = const_cast<cIGZVariant *>(lastProperty->GetPropertyValue());
				lastUsed->SetValUint32(used->AsSint32());
			}
			used->SetValSint32(0);
		}
	}
}
#pragma code_seg()
