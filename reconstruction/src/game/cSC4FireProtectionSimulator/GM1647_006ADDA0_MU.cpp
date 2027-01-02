#include <vector>
#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cISCResExemplar.h"
#include "cSC4FireProtectionSimulator.h"
#include "cSCPropertyHelp.h"
#include "SC4Point.h"

extern cIGZPersistResourceManager *gResourceManager_00B43CA8;

#pragma code_seg(".text$006ADDA0")
void cSC4FireProtectionSimulator::ReadSimulatorTunableValues()
{
	tractSize = 2;
	daysPerCycle = 50;

	std::vector<SC4Point<float> > efficiencyPoints;
	efficiencyPoints.push_back(SC4Point<float>(0.0f, 0.0f));
	efficiencyPoints.push_back(SC4Point<float>(100.0f, 100.0f));
	efficiencyPoints.push_back(SC4Point<float>(120.0f, 110.0f));
	efficiencyCurve.SetResponseCurveData(efficiencyPoints);
	maxFundingPercentage.value = 1.2f;
	strikeEfficiencyFactor = 0.5f;
	strikeEndFunding.value = 0.9f;
	noRoadAccessFactor = 0.8f;

	std::vector<SC4Point<float> > strikePoints;
	strikePoints.push_back(SC4Point<float>(0.0f, 20.0f));
	strikePoints.push_back(SC4Point<float>(100.0f, 100.0f));
	strikeChanceCurve.SetResponseCurveData(strikePoints);
	maxStrikeDays = 60;

	cGZPersistResourceKey key;
	key.type = 0x6534284a;
	key.group = 0xe7e2c2db;
	key.instance = 0x68f5524a;
	cISCResExemplar *exemplar;
	if (gResourceManager_00B43CA8->GetResource(key, 0xa52160f5, (void **)&exemplar, 0, 0))
	{
		cISCPropertyHolder *properties = exemplar->AsISCPropertyHolder();
		strikeChanceCurve.SetResponseCurveData(key, 0x29233e98);
		efficiencyCurve.SetResponseCurveData(key, 0x29233e8d);
		cSCPropertyHelp::GetPropertyValue(properties, 0x29233e8f, maxFundingPercentage);
		cSCPropertyHelp::GetPropertyValue(properties, 0x29233e94, strikeEfficiencyFactor);
		cSCPropertyHelp::GetPropertyValue(properties, 0x29233e96, strikeEndFunding);
		cSCPropertyHelp::GetPropertyValue(properties, 0x69b425db, noRoadAccessFactor);
		cSCPropertyHelp::GetPropertyValue(properties, 0x29233e95, maxStrikeDays);
		exemplar->Release();
	}
}
#pragma code_seg()
