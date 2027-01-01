// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string>
#include "gzcom.h"

#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cISC4EffectsManager.h"
#include "cISC4Simulator.h"
#include "cISC4VisualEffect.h"
#include "cISTETerrain.h"
#include "cISC4GrowthDeveloper.h"
#include "cSC4ResidentialSimulator.h"
extern const float gVectorZero_00B4AF94_006FA450;                       // 0xB4AF94
struct cS3DVector3_006FA450
{
	float x, y, z;
	cS3DVector3_006FA450() : x(gVectorZero_00B4AF94_006FA450), y(gVectorZero_00B4AF94_006FA450), z(gVectorZero_00B4AF94_006FA450) {}
	cS3DVector3_006FA450(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_006FA450(const cS3DVector3_006FA450 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_006FA450 &operator=(const cS3DVector3_006FA450 &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct cS3DMatrix3_006FA450
{
	cS3DVector3_006FA450 row[3];
	// codegen-only: __forceinline (plain inline leaves a call)
	__forceinline cS3DMatrix3_006FA450() {}
	void SetIdentity()
	{
		row[0].x = 1.0f; row[1].x = 0.0f; row[2].x = 0.0f;
		row[0].y = 0.0f; row[1].y = 1.0f; row[2].y = 0.0f;
		row[0].z = 0.0f; row[1].z = 0.0f; row[2].z = 1.0f;
	}
};
struct cS3DTransform
{
	uint8_t serial;           // +0x00, change counter
	uint8_t flags;            // +0x01: 1 = moved, 2 = scaled, 4 = rotated
	cS3DMatrix3_006FA450 rotation;     // +0x04
	cS3DVector3_006FA450 position;     // +0x28
	float scale;              // +0x34
	// codegen-only: __forceinline (plain inline leaves a call)
	__forceinline cS3DTransform(const cS3DVector3_006FA450 &position_) : position(position_)
	{
		rotation.SetIdentity();
		scale = 1.0f;
		flags = 1;
		serial = 1;
	}
};
extern cISC4EffectsManager *gEffectsManager_006FA450;                   // 0xB43D1C
inline cISC4EffectsManager *GetEffectsManager_006FA450() { return gEffectsManager_006FA450; }
extern cISTETerrain *gTerrain_006FA450;                                 // 0xB43CF4
extern cISC4Simulator *gSimulator_006FA450;                             // 0xB43D5C
// The grid is passed by reference: the binary reads the member again for the second call.
inline void ScaleValue_006FA450(cISC4SimGrid<float> *&grid, int x, int z, float factor)
{
	float value = grid->GetTractValue(x, z) * factor;
	grid->SetTractValue(x, z, value);
}
#pragma code_seg(".text$006FA450")
void cSC4ResidentialSimulator::DoPopulationChange(const tPopulationTunableValues &values, int32_t tractX, int32_t tractZ)
{
	cRZString effectName("buzzards");
	cISC4SimGrid<uint16_t> *lowWealthGrid = reinterpret_cast<cISC4SimGrid<uint16_t> *>(developers[0]->GetPopulationMap());
	cISC4SimGrid<uint16_t> *mediumWealthGrid = reinterpret_cast<cISC4SimGrid<uint16_t> *>(developers[1]->GetPopulationMap());
	cISC4SimGrid<uint16_t> *highWealthGrid = reinterpret_cast<cISC4SimGrid<uint16_t> *>(developers[2]->GetPopulationMap());
	int cellSize = populationGrids[0]->GetTractSize();
	float hqDecay = values.hqDecay;
	int cityX = cellSize * tractX;
	int cityZ = cellSize * tractZ;
	hqDecay += values.pollutionEffect[0].GetOutputValue(GetPollutionTractValue(0, cityX, cityZ, cellSize));
	hqDecay += values.pollutionEffect[1].GetOutputValue(GetPollutionTractValue(1, cityX, cityZ, cellSize));
	hqDecay += values.pollutionEffect[2].GetOutputValue(GetPollutionTractValue(2, cityX, cityZ, cellSize));

	bool effectStarted = false;
	for (int i = 0; i < 3; ++i)
	{
		float value = eqGrids[i]->GetTractValue(tractX, tractZ) - values.eqDecay;
		if (value < 0.0f)
			value = 0.0f;
		eqGrids[i]->SetTractValue(tractX, tractZ, value);
		value = hqGrids[i]->GetTractValue(tractX, tractZ) - hqDecay;
		if (value < 0.0f)
			value = 0.0f;
		hqGrids[i]->SetTractValue(tractX, tractZ, value);
		if (value < values.buzzardHQ && !effectStarted && populationGrids[i]->GetTractValue(tractX, tractZ) != 0
			&& random.RandomDoubleRangeUniform(0.0, 100.0) < values.buzzardChance)
		{
			cRZAutoRefCount<cISC4VisualEffect> effect;
			GetEffectsManager_006FA450()->CreateVisualEffect(effectName.ToChar(), reinterpret_cast<cISC4VisualEffect **>(effect.AsPPVoid()));
			if (effect)
			{
				cS3DVector3_006FA450 position;
				position.x = (eqGrids[i]->GetTractWidthX() * tractX) + (eqGrids[i]->GetTractWidthX() * 0.5f);
				position.z = (eqGrids[i]->GetTractWidthZ() * tractZ) + (eqGrids[i]->GetTractWidthZ() * 0.5f);
				position.y = gTerrain_006FA450->GetAltitude(position.x, position.z) + values.buzzardHeight
					+ random.RandomDoubleRangeUniform(-values.buzzardHeightJitter, values.buzzardHeightJitter);
				cS3DTransform transform(position);
				effect->SetSourceTransform(transform);
				effect->Start(0);
				effectStarted = true;
			}
		}
	}

	unsigned short count[3];
	count[0] = lowWealthGrid->GetTractValue(tractX, tractZ);
	count[1] = mediumWealthGrid->GetTractValue(tractX, tractZ);
	count[2] = highWealthGrid->GetTractValue(tractX, tractZ);
	unsigned short oldCount[3];
	short added[3];
	bool grown = false;
	int total = 0;
	for (int i = 0; i < 3; ++i)
	{
		total += count[i];
		oldCount[i] = populationGrids[i]->GetTractValue(tractX, tractZ);
		populationGrids[i]->SetTractValue(tractX, tractZ, count[i]);
		newPopulation += count[i];
		if (oldCount[i] < count[i])
		{
			added[i] = count[i] - oldCount[i];
			float eq = eqGrids[i]->GetTractValue(tractX, tractZ);
			float parts = eq > 0.0f ? 2.0f : 1.0f;
			float newEQ = ((eq + values.newResidentEQ[i]) / parts * added[i] + oldCount[i] * eq) / count[i];
			if (newEQ > 200.0f)
				newEQ = 200.0f;
			eqGrids[i]->SetTractValue(tractX, tractZ, newEQ);
			float hq = hqGrids[i]->GetTractValue(tractX, tractZ);
			parts = hq > 0.0f ? 2.0f : 1.0f;
			float newHQ = ((hq + values.newResidentHQ[i]) / parts * added[i] + oldCount[i] * hq) / count[i];
			if (newHQ > 200.0f)
				newHQ = 200.0f;
			hqGrids[i]->SetTractValue(tractX, tractZ, newHQ);
			grown = true;
		}
		else
			added[i] = 0;
		if (count[i] == 0)
		{
			eqGrids[i]->SetTractValue(tractX, tractZ, 0.0f);
			hqGrids[i]->SetTractValue(tractX, tractZ, 0.0f);
		}
	}

	unsigned char oldAge = averageAgeMap->GetTractValue(tractX, tractZ);
	if (total != 0)
	{
		int month;
		gSimulator_006FA450->GetSimDate(0, reinterpret_cast<uint32_t *>(&month), 0, 0, 0);
		if (month == 12)
			++oldAge;
	}
	else
		oldAge = 0;
	int newAge = oldAge;
	if (grown)
	{
		int people = count[0] + count[1] + count[2];
		if (people != 0)
			newAge = ((oldCount[0] + oldCount[1] + oldCount[2]) * newAge + added[0] * values.newResidentAge[0]
				+ added[1] * values.newResidentAge[1] + added[2] * values.newResidentAge[2]) / people;
		else
			newAge = 0;
	}

	int lifeExpectancy = GetCellLifeExpectancy(populationGrids[0]->GetTractSize() * tractX, populationGrids[0]->GetTractSize() * tractZ);
	if (newAge > lifeExpectancy)
	{
		newAge = values.inheritedAge;
		for (int i = 0; i < 3; ++i)
		{
			ScaleValue_006FA450(eqGrids[i], tractX, tractZ, values.inheritedEQ);
			ScaleValue_006FA450(hqGrids[i], tractX, tractZ, values.inheritedHQ);
		}
	}
	averageAgeMap->SetTractValue(tractX, tractZ, newAge);
	totalLifeExpectancy += lifeExpectancy * total;
	unsigned ageGroup = (newAge - 20) / 3;
	if (ageGroup >= 20)
		ageGroup = 19;
	for (int i = 0; i < 3; ++i)
	{
		int people = populationGrids[i]->GetTractValue(tractX, tractZ);
		int eq = (int)eqGrids[i]->GetTractValue(tractX, tractZ);
		populationByAge[ageGroup] += people;
		educationByAge[ageGroup] += eq * people;
	}
}
#pragma code_seg()
