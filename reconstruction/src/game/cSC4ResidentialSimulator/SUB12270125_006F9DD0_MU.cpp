#include "cSC4ResidentialSimulator.h"

// cSC4ResidentialSimulator::GetHealthSystemRating: patients treated per resident, clamped to the maximum rating.

extern SC4Percentage DAT_00b4af90_006F9DD0;   // lowest rating
extern SC4Percentage DAT_00b0d440_006F9DD0;   // highest rating (1.0)

#pragma code_seg(".text$006F9DD0")
SC4Percentage cSC4ResidentialSimulator::GetHealthSystemRating()
{
	uint32_t patients = 0;
	tQueryData data;
	for (uint32_t i = 0; i < hospitals.size(); ++i)
	{
		for (tOccupantList::iterator it = hospitals[i].begin(), last = hospitals[i].end(); it != last; ++it)
		{
			GetHospitalQueryData(*it, &data);
			patients += data.demand;
		}
	}
	SC4Percentage rating;
	if (patients != 0)
	{
		if (GetPopulation() != 0)
			rating = SC4Percentage((float)patients / (float)GetPopulation());
		else
			rating = DAT_00b0d440_006F9DD0;
	}
	else
		rating = DAT_00b4af90_006F9DD0;
	if (rating.value > DAT_00b0d440_006F9DD0.value)
		rating = DAT_00b0d440_006F9DD0;
	return rating;
}
#pragma code_seg()
