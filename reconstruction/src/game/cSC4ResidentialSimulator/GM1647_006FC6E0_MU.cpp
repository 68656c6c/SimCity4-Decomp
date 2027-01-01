#include <vector>
#include "SC4Point.h"
#include "cGZPersistResourceKey.h"
#include "cIGZPersistResource.h"
#include "cIGZPersistResourceManager.h"
#include "cSC4ResidentialSimulator.h"

extern cIGZPersistResourceManager *DAT_00b43ca8_006FC6E0;
extern SC4Percentage DAT_00b4af90_006FC6E0;

#pragma code_seg(".text$006FC6E0")
SC4Percentage cSC4ResidentialSimulator::GetCellWorkforcePercent(uint32_t cellX, uint32_t cellZ)
{
	cIGZPersistResource *exemplar;
	cGZPersistResourceKey key(0x6534284a, 0xe7e2c2db, 0x69189c84);
	if (DAT_00b43ca8_006FC6E0->GetResource(key, 0xa52160f5, reinterpret_cast<void **>(&exemplar), 0, 0))
	{
		cSC4ResponseCurve curve;
		std::vector<SC4Point<float> > points;
		points.push_back(SC4Point<float>(0.0f, 0.0f));
		points.push_back(SC4Point<float>(200.0f, 100.0f));
		curve.SetResponseCurveData(points);
		curve.SetResponseCurveData(key, 0x4941a92b);
		uint8_t lifeExpectancy = GetCellLifeExpectancy(cellX, cellZ);
		exemplar->Release();
		float percent = curve.GetOutputValue(lifeExpectancy);
		return percent * 0.01f;
	}
	return DAT_00b4af90_006FC6E0;
}
#pragma code_seg()
