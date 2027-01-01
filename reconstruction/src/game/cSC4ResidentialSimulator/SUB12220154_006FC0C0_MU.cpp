#include <vector>
#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cISCResExemplar.h"
#include "cSCPropertyHelp.h"
#include "cSC4ResidentialSimulator.h"

// Stands for the STL's __false_type. The original does not clear this temporary, which
// needs a constructor; the __false_type of this build's STLport has none.
struct sNotPodTag_006FC0C0 { sNotPodTag_006FC0C0() {} };
struct CurvePointVector_006FC0C0 : std::vector<SC4Point<float> >
{
	// 0x7C61A0, the vector's _M_insert_overflow.
	// codegen-only: body visible and noinline, because the original calls it but keeps the unused tag
	// in the same stack slot as another live local, so it knew that the tag does not escape.
	__declspec(noinline) void InsertOverflow_006FC0C0(SC4Point<float> *position, const SC4Point<float> &value, const sNotPodTag_006FC0C0 &tag, size_t count, bool atEnd)
	{
		_M_insert_overflow(position, value, std::__false_type(), count, atEnd);
	}
	void push_back(const SC4Point<float> &value)
	{
		if (_M_finish != _M_end_of_storage._M_data)
		{
			std::_Construct(_M_finish, value);
			++_M_finish;
		}
		else
			InsertOverflow_006FC0C0(_M_finish, value, sNotPodTag_006FC0C0(), 1, true);
	}
};
extern cIGZPersistResourceManager *gResourceManager_006FC0C0;   // 0xB43CA8
#pragma code_seg(".text$006FC0C0")
void cSC4ResidentialSimulator::ReadTunablePopulationValues(tPopulationTunableValues &values)
{
	typedef std::list<tOrdinanceEffects>::iterator tEffectIterator;
	float eqDecayFactor = 1.0f;
	for (tEffectIterator it = schoolEffects.begin(); it != schoolEffects.end(); ++it)
		eqDecayFactor *= it->decayFactor;
	float hqDecayFactor = 1.0f;
	for (tEffectIterator it = hospitalEffects.begin(); it != hospitalEffects.end(); ++it)
		hqDecayFactor *= it->decayFactor;

	values.eqDecay = 1.0f;
	values.hqDecay = 1.0f;
	values.newResidentAge[0] = 25;
	values.newResidentAge[1] = 30;
	values.newResidentAge[2] = 35;
	values.inheritedAge = 40;
	values.inheritedEQ.value = 0.7f;
	values.inheritedHQ.value = 0.7f;
	values.newResidentEQ[0] = 4.0f;
	values.newResidentEQ[1] = 6.0f;
	values.newResidentEQ[2] = 8.0f;
	values.buzzardHQ = 0.0f;
	values.buzzardHeight = 0.0f;
	values.buzzardHeightJitter = 0.0f;
	values.buzzardChance = 0.0f;

	cISCResExemplar *exemplar;
	cGZPersistResourceKey key(0x6534284a, 0xe7e2c2db, 0x69189c84);
	if (gResourceManager_006FC0C0->GetResource(key, 0xa52160f5, reinterpret_cast<void **>(&exemplar), 0, 0))
	{
		cISCPropertyHolder *holder = exemplar->AsISCPropertyHolder();
		cSCPropertyHelp::GetPropertyValue(holder, 0xc929c433, values.eqDecay);
		cSCPropertyHelp::GetPropertyValue(holder, 0x0929c439, values.hqDecay);
		cSCPropertyHelp::GetPropertyValue(holder, 0xc929c652, values.newResidentAge[0]);
		cSCPropertyHelp::GetPropertyValue(holder, 0x0929cc30, values.newResidentAge[1]);
		cSCPropertyHelp::GetPropertyValue(holder, 0x0929cc36, values.newResidentAge[2]);
		cSCPropertyHelp::GetPropertyValue(holder, 0xca027307, values.inheritedAge);
		cSCPropertyHelp::GetPropertyValue(holder, 0xca027325, values.inheritedEQ);
		cSCPropertyHelp::GetPropertyValue(holder, 0xca027328, values.inheritedHQ);
		cSCPropertyHelp::GetPropertyValue(holder, 0xc929cc58, values.newResidentEQ[0]);
		cSCPropertyHelp::GetPropertyValue(holder, 0x0929cc65, values.newResidentEQ[1]);
		cSCPropertyHelp::GetPropertyValue(holder, 0x2929cc6b, values.newResidentEQ[2]);
		cSCPropertyHelp::GetPropertyValue(holder, 0xc929cc8d, values.newResidentHQ[0]);
		cSCPropertyHelp::GetPropertyValue(holder, 0x6929cc92, values.newResidentHQ[1]);
		cSCPropertyHelp::GetPropertyValue(holder, 0x4929cc97, values.newResidentHQ[2]);
		cSCPropertyHelp::GetPropertyValue(holder, 0x6ab70da7, values.buzzardHQ);
		cSCPropertyHelp::GetPropertyValue(holder, 0x6ab71654, values.buzzardHeight);
		cSCPropertyHelp::GetPropertyValue(holder, 0x4ab71659, values.buzzardHeightJitter);
		cSCPropertyHelp::GetPropertyValue(holder, 0x4ab70dac, values.buzzardChance);

		CurvePointVector_006FC0C0 points;
		points.push_back(SC4Point<float>(0.0f, 0.0f));
		points.push_back(SC4Point<float>(32000.0f, 100.0f));
		values.pollutionEffect[0].SetResponseCurveData(points);
		values.pollutionEffect[1].SetResponseCurveData(points);
		values.pollutionEffect[2].SetResponseCurveData(points);
		values.pollutionEffect[0].SetResponseCurveData(key, 0x6941b022);
		values.pollutionEffect[1].SetResponseCurveData(key, 0xa941b028);
		values.pollutionEffect[2].SetResponseCurveData(key, 0xc941b02e);
		exemplar->Release();
	}
	values.eqDecay *= eqDecayFactor;
	values.hqDecay *= hqDecayFactor;
	areTunableValuesRead = true;
}
#pragma code_seg()
