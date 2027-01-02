#include "cSC4Lot.h"
#include "cISC4TrafficSimulator.h"

extern "C" int abs(int);
#pragma intrinsic(abs)

extern cISC4TrafficSimulator *DAT_00b43da8;

template <class T> __forceinline const T &maxref_006BF6A0(const T &a, const T &b) { return a < b ? b : a; }
__forceinline int FastRound_006BF6A0(float f)
{
	f += 12582912.0f;
	return *(int *)&f - 0x4b400000;
}
__forceinline float Ratio_006BF6A0(float a, float b) { return a / b; }

#pragma code_seg(".text$006BF6A0")
// tells the traffic simulator about the jobs that differ by more than a tenth from the stored capacity
void cSC4Lot::UpdateJobs()
{
	cISC4TrafficSimulator *simulator = DAT_00b43da8;
	if (!simulator)
		return;
	cISCPropertyHolder *holder = AsPropertyHolder();
	{
		int wanted = FastRound_006BF6A0(mTravelJobs[0]);
		int current = simulator->GetMaxTripCapacity(holder, 0);
		if (wanted != current)
		{
			if (Ratio_006BF6A0(abs(wanted - current), maxref_006BF6A0(wanted, current)) > 0.1f)
				simulator->SetMaxTripCapacity(holder, 0, wanted);
		}
	}
	{
		int wanted = FastRound_006BF6A0(mTravelJobs[1]);
		int current = simulator->GetMaxTripCapacity(holder, 0);   // compares with the value of index 0 (the first wealth type) here and below, in the original too
		if (wanted != current)
		{
			if (Ratio_006BF6A0(abs(wanted - current), maxref_006BF6A0(wanted, current)) > 0.1f)
				simulator->SetMaxTripCapacity(holder, 1, wanted);
		}
	}
	{
		int wanted = FastRound_006BF6A0(mTravelJobs[2]);
		int current = simulator->GetMaxTripCapacity(holder, 0);
		if (wanted != current)
		{
			if (Ratio_006BF6A0(abs(wanted - current), maxref_006BF6A0(wanted, current)) > 0.1f)
				simulator->SetMaxTripCapacity(holder, 2, wanted);
		}
	}
}
#pragma code_seg()
