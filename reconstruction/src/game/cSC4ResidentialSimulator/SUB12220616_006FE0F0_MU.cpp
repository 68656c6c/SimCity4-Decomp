#include <vector>
#include "cISC4Ordinance.h"
#include "cISC4OrdinanceSimulator.h"
#include "cISCPropertyHolder.h"
#include "cSCPropertyHelp.h"
#include "cSC4ResidentialSimulator.h"

typedef std::vector<SC4Point<float> > tCurvePoints_006FE0F0;
class cISCProperty;
extern cISC4OrdinanceSimulator *gOrdinanceSimulator_006FE0F0;                  // 0x00B43D90
void *operator new[](unsigned int size);                              // 0x005E55E0
void operator delete[](void *memory);                                 // 0x005E5620
// The ids of the active ordinances: up to 63 are kept in the object itself, more on the heap.
class cActiveOrdinanceIds_006FE0F0
{
public:
	cActiveOrdinanceIds_006FE0F0() : capacity(-1), heap(0) {}
	~cActiveOrdinanceIds_006FE0F0()
	{
		if (capacity != -1 && heap)
			delete[] heap;
	}
	 uint32_t *Allocate(uint32_t count)
	{
		if (capacity == -1)
		{
			capacity = count;
			if (count < 64)
				return buffer;
			heap = new uint32_t[count];
			return heap;
		}
		return new uint32_t[count];
	}
private:
	int capacity;
	uint32_t *heap;
	uint32_t buffer[64];
};
#pragma code_seg(".text$006FE0F0")
void cSC4ResidentialSimulator::GetOrdinanceEffects(std::list<tOrdinanceEffects> &hospitalResult, std::list<tOrdinanceEffects> &schoolResult)
{
	cISC4OrdinanceSimulator *simulator = gOrdinanceSimulator_006FE0F0;
	cActiveOrdinanceIds_006FE0F0 activeIds;
	uint32_t count = simulator->GetOrdinanceOnCount();
	uint32_t *ids = activeIds.Allocate(count);
	tOrdinanceEffects hospitalEffect;
	tOrdinanceEffects schoolEffect;
	tCurvePoints_006FE0F0 points;
	points.push_back(SC4Point<float>(0.0f, 100.0f));
	points.push_back(SC4Point<float>(100.0f, 100.0f));
	simulator->GetOrdinanceOnArray(ids, count);
	for (uint32_t i = 0; i < count; ++i)
	{
		cISC4Ordinance *ordinance = simulator->GetOrdinanceByID(ids[i]);
		if (ordinance && ordinance->GetMiscProperties())
		{
			float factor;
			float percent;
			bool anySet;
			cISCProperty *property;
			anySet = false;
			schoolEffect.radiusFactor = 1.0f;
			schoolEffect.distanceCurve.SetResponseCurveData(points);
			schoolEffect.strengthFactor = 1.0f;
			schoolEffect.decayFactor = 1.0f;
			schoolEffect.capacityFactor = 1.0f;
			schoolEffect.ageCurve.SetResponseCurveData(points);
			schoolEffect.affectedValues.clear();
			if (cSCPropertyHelp::GetPropertyValue(ordinance->GetMiscProperties(), 0xa91b3af4, factor))
			{
				anySet = true;
				schoolEffect.radiusFactor = factor * 0.01f;
			}
			property = ordinance->GetMiscProperties()->GetProperty(0xa91b3afa);
			if (property)
			{
				schoolEffect.distanceCurve.SetResponseCurveData(property);
				anySet = true;
			}
			if (cSCPropertyHelp::GetPropertyValue(ordinance->GetMiscProperties(), 0xa92d9d7a, percent))
			{
				anySet = true;
				schoolEffect.strengthFactor = percent * 0.01f;
			}
			if (cSCPropertyHelp::GetPropertyValue(ordinance->GetMiscProperties(), 0x692ef65a, percent))
			{
				anySet = true;
				schoolEffect.decayFactor = percent * 0.01f;
			}
			if (cSCPropertyHelp::GetPropertyValue(ordinance->GetMiscProperties(), 0x892d9d02, percent))
			{
				anySet = true;
				schoolEffect.capacityFactor = percent * 0.01f;
			}
			property = ordinance->GetMiscProperties()->GetProperty(0xc91b3b02);
			if (property)
			{
				schoolEffect.ageCurve.SetResponseCurveData(property);
				anySet = true;
			}
			if (anySet)
				schoolResult.push_back(schoolEffect);
			anySet = false;
			hospitalEffect.radiusFactor = 1.0f;
			hospitalEffect.distanceCurve.SetResponseCurveData(points);
			hospitalEffect.strengthFactor = 1.0f;
			hospitalEffect.decayFactor = 1.0f;
			hospitalEffect.capacityFactor = 1.0f;
			hospitalEffect.ageCurve.SetResponseCurveData(points);
			hospitalEffect.affectedValues.clear();
			if (cSCPropertyHelp::GetPropertyValue(ordinance->GetMiscProperties(), 0x491b3ad5, factor))
			{
				anySet = true;
				hospitalEffect.radiusFactor = factor * 0.01f;
			}
			property = ordinance->GetMiscProperties()->GetProperty(0x891b3ae6);
			if (property)
			{
				hospitalEffect.distanceCurve.SetResponseCurveData(property);
				anySet = true;
			}
			if (cSCPropertyHelp::GetPropertyValue(ordinance->GetMiscProperties(), 0xe91b3aee, percent))
			{
				anySet = true;
				hospitalEffect.strengthFactor = percent * 0.01f;
			}
			if (cSCPropertyHelp::GetPropertyValue(ordinance->GetMiscProperties(), 0xc92d9c7a, percent))
			{
				anySet = true;
				hospitalEffect.decayFactor = percent * 0.01f;
			}
			if (cSCPropertyHelp::GetPropertyValue(ordinance->GetMiscProperties(), 0x092d909b, percent))
			{
				anySet = true;
				hospitalEffect.capacityFactor = percent * 0.01f;
			}
			property = ordinance->GetMiscProperties()->GetProperty(0xe92d9db4);
			if (property)
			{
				hospitalEffect.ageCurve.SetResponseCurveData(property);
				anySet = true;
			}
			if (anySet)
				hospitalResult.push_back(hospitalEffect);
		}
	}
}
#pragma code_seg()
