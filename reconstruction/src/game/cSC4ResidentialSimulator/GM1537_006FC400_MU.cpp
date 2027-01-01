#include <vector>
#include "SC4Point.h"
#include "cISCPropertyHolder.h"
#include "cSC4ResidentialSimulator.h"

#pragma code_seg(".text$006FC400")
void cSC4ResidentialSimulator::GetPropertyHolderCurveData(cISCPropertyHolder *holder, cSC4ResponseCurve &ageCurve, cSC4ResponseCurve &wealthCurve, cSC4ResponseCurve &distanceCurve, bool isSchool)
{
	uint32_t ids[6];
	ids[0] = 0xc9299662;
	ids[1] = 0xc92d7ec0;
	ids[2] = 0xe921a936;
	ids[3] = 0xa92ae3bd;
	ids[4] = 0xa92d9fcd;
	ids[5] = 0x2921a9cc;
	std::vector<SC4Point<float> > points;
	points.push_back(SC4Point<float>(0.0f, 100.0f));
	points.push_back(SC4Point<float>(100.0f, 100.0f));
	uint32_t *curveIDs = isSchool ? &ids[0] : &ids[3];
	cISCProperty *property = holder->GetProperty(curveIDs[0]);
	if (property)
		ageCurve.SetResponseCurveData(property);
	else
		ageCurve.SetResponseCurveData(points);
	property = holder->GetProperty(curveIDs[1]);
	if (property)
		wealthCurve.SetResponseCurveData(property);
	else
		wealthCurve.SetResponseCurveData(points);
	property = holder->GetProperty(curveIDs[2]);
	if (property)
		distanceCurve.SetResponseCurveData(property);
	else
		distanceCurve.SetResponseCurveData(points);
}
#pragma code_seg()
