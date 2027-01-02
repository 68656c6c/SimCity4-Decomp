#include <algorithm>
#include "cISC4PowerPoleOccupant.h"
#include "cSC4PowerSimulator.h"

#pragma code_seg(".text$006EC3F0")
// Turns the distress flag of as many poles on or off as the funding asks for, in random order.
void cSC4PowerSimulator::ApplyPoleFunding(const SC4Percentage &funding)
{
	poleDistress -= poleFundingCurve.GetOutputValue(funding.value * 100.0f);
	if (poleDistress > 1.0)
		poleDistress = 1.0f;
	else if (poleDistress < 0.0)
		poleDistress = 0.0f;
	uint32_t wanted = (uint32_t)(powerPoleCount * poleDistress);
	if (wanted == distressedPoleCount)
		return;
	std::vector<cISC4PowerPoleOccupant *> poles(powerPoles);
	std::random_shuffle(poles.begin(), poles.end());
	for (std::vector<cISC4PowerPoleOccupant *>::iterator it = poles.begin(); it != poles.end(); )
	{
		if (wanted == distressedPoleCount)
			break;
		cISC4PowerPoleOccupant *pole = *it++;
		int32_t x, z;
		pole->GetCell(x, z);
		if (pole->GetDistressed())
		{
			if (distressedPoleCount > wanted)
			{
				pole->SetDistressed(false);
				distressedPoleCount--;
			}
		}
		else if (distressedPoleCount < wanted)
		{
			pole->SetDistressed(true);
			distressedPoleCount++;
		}
	}
}
#pragma code_seg()
