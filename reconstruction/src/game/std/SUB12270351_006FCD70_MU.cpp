#include "cSC4ResidentialSimulator.h"

#pragma code_seg(".text$006FCD70")
void cSC4ResidentialSimulator::GetOrdinanceCurveListsForOccupant(cISC4Occupant *occupant, uint32_t effectProperty, std::list<tOrdinanceEffects> &effects,
	std::list<cSC4ResponseCurve> &distanceCurves, std::list<cSC4ResponseCurve> &ageCurves)
{
	std::list<tOrdinanceEffects>::iterator end = effects.end();
	std::list<tOrdinanceEffects>::iterator i = effects.begin();
	distanceCurves.clear();
	ageCurves.clear();
	for (; i != end; ++i)
	{
		distanceCurves.push_back((*i).distanceCurve);
		ageCurves.push_back((*i).ageCurve);
	}
}
#pragma code_seg()
