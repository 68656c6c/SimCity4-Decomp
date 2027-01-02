#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cISC4OrdinanceSimulator.h"
#include "cISCResExemplar.h"
#include "cSC4PowerSimulator.h"
#include "cSCPropertyHelp.h"
#include "SC4Point.h"

extern cISC4OrdinanceSimulator *gOrdinanceSimulator_00B43D90;
extern cIGZPersistResourceManager *gResourceManager_00B43CA8;

#pragma code_seg(".text$006ED1C0")
void cSC4PowerSimulator::ReadSimulatorTunableValues()
{
	cIGZPersistResourceManager *resourceManager = gResourceManager_00B43CA8;
	cGZPersistResourceKey key;
	key.type = 0x6534284a;
	key.group = 0xe7e2c2db;
	key.instance = 0xc911e35b;
	wireRadius = 2;
	unknown_0x2b4 = 1.1f;
	maxFunding.value = 1.2f;
	std::vector<SC4Point<float> > points;
	points.push_back(SC4Point<float>(0.0f, 0.0f));
	points.push_back(SC4Point<float>(100.0f, 100.0f));
	points.push_back(SC4Point<float>(120.0f, 110.0f));
	efficiencyCurve.SetResponseCurveData(points);
	points.clear();
	points.push_back(SC4Point<float>(0.0f, 1.0f));
	points.push_back(SC4Point<float>(1.0f, 1.0f));
	agingByFundingCurve.SetResponseCurveData(points);
	agingByLoadCurve.SetResponseCurveData(points);
	points.clear();
	points.push_back(SC4Point<float>(0.0f, 20.0f));
	points.push_back(SC4Point<float>(100.0f, 100.0f));
	unknown_0x388.SetResponseCurveData(points);
	points.clear();
	points.push_back(SC4Point<float>(0.0f, -0.02f));
	points.push_back(SC4Point<float>(120.0f, 0.01f));
	poleFundingCurve.SetResponseCurveData(points);
	strikeEfficiency.value = 0.5f;
	unknown_0x370 = 10;
	unknown_0x374 = 0.9f;
	unknown_0x364 = 0.6f;
	cISCResExemplar *exemplar;
	if (resourceManager->GetResource(key, 0xa52160f5, (void **)&exemplar, 0, 0))
	{
		cISCPropertyHolder *properties = exemplar->AsISCPropertyHolder();
		float percent;
		cSCPropertyHelp::GetPropertyValue(properties, 0xa911e2f1, wireRadius);
		if (cSCPropertyHelp::GetPropertyValue(properties, 0xe911e2fc, unknown_0x2b4))
			unknown_0x2b4 = 0.01f * unknown_0x2b4;
		if (cSCPropertyHelp::GetPropertyValue(properties, 0x29121e8b, percent))
			unknown_0x364 = percent * 0.01f;
		efficiencyCurve.SetResponseCurveData(key, 0x6911e2df);
		if (cSCPropertyHelp::GetPropertyValue(properties, 0xe911e2d1, percent))
			maxFunding = percent * 0.01f;
		if (cSCPropertyHelp::GetPropertyValue(properties, 0x9122027, percent))
			strikeEfficiency = percent * 0.01f;
		cSCPropertyHelp::GetPropertyValue(properties, 0x2912202e, unknown_0x370);
		if (cSCPropertyHelp::GetPropertyValue(properties, 0x49122036, percent))
			unknown_0x374 = percent * 0.01f;
		unknown_0x388.SetResponseCurveData(key, 0x911e2e6);
		agingByFundingCurve.SetResponseCurveData(key, 0x911e2e8);
		agingByLoadCurve.SetResponseCurveData(key, 0x911e2e9);
		poleFundingCurve.SetResponseCurveData(key, 0xaa713782);
		exemplar->Release();
	}
	consumptionFactor = gOrdinanceSimulator_00B43D90->GetCumulativeFactor(0x911e117, 0);
}
#pragma code_seg()
