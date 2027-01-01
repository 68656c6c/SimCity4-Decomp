#include "cSC4ResidentialSimulator.h"

// cSC4ResidentialSimulator::GetSchoolSystemRating: students per resident, clamped to the maximum rating.

extern SC4Percentage DAT_00b4af90_006F9F20;   // lowest rating
extern SC4Percentage DAT_00b0d440_006F9F20;   // highest rating (1.0)

#pragma code_seg(".text$006F9F20")
SC4Percentage cSC4ResidentialSimulator::GetSchoolSystemRating()
{
	uint32_t students = 0;
	tQueryData data;
	for (uint32_t i = 0; i < schools.size(); ++i)
	{
		for (tOccupantList::iterator it = schools[i].begin(), last = schools[i].end(); it != last; ++it)
		{
			GetSchoolQueryData(*it, &data);
			students += data.demand;
		}
	}
	SC4Percentage rating;
	if (students != 0)
	{
		if (GetPopulation() != 0)
			rating = SC4Percentage((float)students / (float)GetPopulation());
		else
			rating = DAT_00b0d440_006F9F20;
	}
	else
		rating = DAT_00b4af90_006F9F20;
	if (rating.value > DAT_00b0d440_006F9F20.value)
		rating = DAT_00b0d440_006F9F20;
	return rating;
}
#pragma code_seg()
