#include <vector>
#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cIGZVariant.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cISCResExemplar.h"
#include "cSC4PoliceSimulator.h"
#include "cSCPropertyHelp.h"
#include "SC4Point.h"

extern cIGZPersistResourceManager *gResourceManager_00B43CA8;

#pragma code_seg(".text$006E2110")
void cSC4PoliceSimulator::ReadSimulatorTunableValues()
{
	tractSize = 2;
	daysPerCycle = 40;
	maxCriminalsFactor.value = 1.1f;

	std::vector<SC4Point<float> > efficiencyPoints;
	efficiencyPoints.push_back(SC4Point<float>(0.0f, 0.0f));
	efficiencyPoints.push_back(SC4Point<float>(100.0f, 100.0f));
	efficiencyPoints.push_back(SC4Point<float>(120.0f, 110.0f));
	efficiencyCurve.SetResponseCurveData(efficiencyPoints);
	jailEfficiencyCurve.SetResponseCurveData(efficiencyPoints);
	maxFundingPercentage.value = 1.2f;
	releaseFactor.value = 0.01f;
	strikeEfficiencyFactor.value = 0.5f;
	maxStrikeDays = 10;
	strikeEndFunding.value = 0.9f;
	arrestThreshold = 16;
	{
		std::vector<SC4Point<float> > strikePoints;
		strikePoints.push_back(SC4Point<float>(0.0f, 20.0f));
		strikePoints.push_back(SC4Point<float>(100.0f, 100.0f));
		strikeChanceCurve.SetResponseCurveData(strikePoints);
	}
	{
		std::vector<SC4Point<float> > jailbreakPoints;
		jailbreakPoints.push_back(SC4Point<float>(0.0f, 20.0f));
		jailbreakPoints.push_back(SC4Point<float>(100.0f, 100.0f));
		jailbreakChanceCurve.SetResponseCurveData(jailbreakPoints);
	}
	jailbreakEndPercentage.value = 0.5f;
	minEscapeFactor = 1.0f;
	maxEscapeFactor = 5.0f;

	cGZPersistResourceKey key;
	key.type = 0x6534284a;
	key.group = 0xe7e2c2db;
	key.instance = 0x28dfcf89;
	cISCResExemplar *exemplar;
	if (gResourceManager_00B43CA8->GetResource(key, 0xa52160f5, (void **)&exemplar, 0, 0))
	{
		cISCPropertyHolder *properties = exemplar->AsISCPropertyHolder();
		cSCPropertyHelp::GetPropertyValue(properties, 0x68ddae92, maxCriminalsFactor);
		efficiencyCurve.SetResponseCurveData(key, 0x68ddae93);
		jailEfficiencyCurve.SetResponseCurveData(key, 0x68ddaea0);
		cSCPropertyHelp::GetPropertyValue(properties, 0x68ddae95, maxFundingPercentage);
		cSCPropertyHelp::GetPropertyValue(properties, 0x68ddae97, releaseFactor);
		cSCPropertyHelp::GetPropertyValue(properties, 0x68ddae9a, strikeEfficiencyFactor);
		cSCPropertyHelp::GetPropertyValue(properties, 0x68ddae9b, maxStrikeDays);
		cSCPropertyHelp::GetPropertyValue(properties, 0x68ddae9c, strikeEndFunding);
		cSCPropertyHelp::GetPropertyValue(properties, 0x68ddae9f, arrestThreshold);
		strikeChanceCurve.SetResponseCurveData(key, 0x68ddae9e);
		jailbreakChanceCurve.SetResponseCurveData(key, 0xea614f63);
		const cISCProperty *property = properties->GetProperty(0xea614f64);
		if (property)
		{
			const cIGZVariant *value = property->GetPropertyValue();
			const float *factors = value->RefFloat32();
			if (value->GetCount() >= 2)
			{
				minEscapeFactor = factors[0] * 0.01f;
				maxEscapeFactor = factors[1] * 0.01f;
			}
		}
		cSCPropertyHelp::GetPropertyValue(properties, 0xea614f65, jailbreakEndPercentage);
		exemplar->Release();
	}
}
#pragma code_seg()
