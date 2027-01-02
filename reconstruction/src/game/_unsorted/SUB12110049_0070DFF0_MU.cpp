#include "cIGZVariant.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cSC4TrafficSimulator.h"

#pragma code_seg(".text$0070DFF0")
// Property 0x8a0b4100 holds 16 or 32 bit numbers in groups of four, by wealth and for freight: the largest number of travellers (0x0070DF90), then this
// one, which CapacityStillAvailable() subtracts from it, then those who arrived (0x0070E050).
uint32_t cSC4TrafficSimulator::GetTripCapacity(cISCPropertyHolder *destination, uint32_t wealth)
{
	int index = wealth + 4;
	const cISCProperty *property = destination->GetProperty(0x8a0b4100);
	if (!property)
		return 0;
	const cIGZVariant *value = property->GetPropertyValue();
	if (value->GetType() == 0x8004)
		return value->RefUint16()[index];
	return value->RefUint32()[index];
}
#pragma code_seg()
