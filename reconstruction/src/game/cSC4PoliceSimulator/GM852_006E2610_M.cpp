#include "cISC4Occupant.h"
#include "cSC4PoliceSimulator.h"
#include "cSCPropertyHelp.h"

// The counts of a station, written as the vector that they are. The game code has its own copy of _M_fill_insert (0x00423320); the name of
// std::vector<uint32_t> is bound to the one of the library code.
struct tCrimeCounts : std::vector<uint32_t>
{
	void FillInsert(iterator position, size_type count, const uint32_t &value);   // 0x00423320

	void resize(size_type count, const uint32_t &value)
	{
		if (count < size())
			_M_finish = _M_start + count;
		else
			FillInsert(end(), count - size(), value);
	}
};

#pragma code_seg(".text$006E2610")
void cSC4PoliceSimulator::UpdatePoliceStationCrimeStats(cISC4Occupant *station, kUpdateCrimeType type)
{
	station->AsPropertyHolder();   // the result is not used
	// Crimes and arrests of the last month, then crimes and arrests of this month.
	tCrimeCounts counts;
	if (!cSCPropertyHelp::GetPropertyValue(station->AsPropertyHolder(), 0x8a70a0b9, counts))
	{
		counts.resize(4, 0);
		counts[0] = 0;
		counts[1] = 0;
		counts[2] = 0;
		counts[3] = 0;
	}
	switch (type)
	{
	case kNewMonth:
		counts[1] = counts[3];
		counts[0] = counts[2];
		counts[3] = 0;
		counts[2] = 0;
		break;
	case kCrimeWithArrest:
		counts[3]++;
	case kUnsolvedCrime:
		counts[2]++;
	}
	cSCPropertyHelp::SetPropertyValue(station->AsPropertyHolder(), 0x8a70a0b9, counts);
}
#pragma code_seg()
