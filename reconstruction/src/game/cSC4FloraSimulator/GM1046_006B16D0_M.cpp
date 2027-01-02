#include "cSC4FloraSimulator.h"

// The largest integer that is not above the value.
__forceinline int FloorToInt(float value)
{
	float shifted = value - 0.5f + 12582912.0f;
	int result = *(int *)&shifted - 0x4b400000;
	int next = result + 1;
	if (value == (float)next)
		result = next;
	return result;
}

#pragma code_seg(".text$006B16D0")
void cSC4FloraSimulator::DoDailySimulation()
{
	float days = removalDaysPerDay + removalDays;
	removalDays = days;
	if (days >= 1.0f)
	{
		removalDays = days - 1.0f;
		removalsDue = removalsPerInterval + removalsDue;
	}
	if (removalsDue >= 1.0f)
	{
		int count = FloorToInt(removalsDue);
		removalsDue = removalsDue - (float)count;
		RemoveDeadFlora(count);
	}
}
#pragma code_seg()
