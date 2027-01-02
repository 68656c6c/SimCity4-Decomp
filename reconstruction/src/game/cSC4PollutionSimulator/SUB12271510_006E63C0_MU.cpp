#include "cISC4City.h"
#include "cISC4EffectsManager.h"
#include "cISC4SimGrid.h"
#include "cISC4VisualEffect.h"
#include "cISTETerrain.h"
#include "cRZRandom.h"
#include "cS3DTransform.h"
#include "cSC4PollutionSimulator.h"

extern cISC4City *gCity_00B43CEC;
extern cISTETerrain *gTerrain_00B43CF4;
extern cRZRandomSuper gRandom_00B49BD0;   // sRandom in the Mac build

#pragma code_seg(".text$006E63C0")
// Visits the tracts of 8 x 8 cells in random order: the worst ones, and the effects that show the pollution of each.
void cSC4PollutionSimulator::UpdatePollutionVisualEffect()
{
	int32_t tractSizeX = (int32_t)(city->CellWidthX() * 8.0f);
	int32_t tractSizeZ = (int32_t)(city->CellWidthZ() * 8.0f);
	int32_t tractColumns = gCity_00B43CEC->CellCountX() / 8;

	effectTractIterator.Reset(true);
	worstAir.value = 0;
	worstWater.value = 0;
	worstGarbage.value = 0;

	int32_t tractX, tractZ;
	while (effectTractIterator.GetNext(&tractX, &tractZ))
	{
		int32_t water = 0, air = 0, radiation = 0, garbage = 0;
		SC4Rect<int32_t> cells;
		cells.left = tractX * 8;
		cells.top = tractZ * 8;
		cells.right = cells.left + 7;
		cells.bottom = cells.top + 7;
		for (int32_t x = cells.left; x <= cells.right; x++)
		{
			for (int32_t z = cells.top; z <= cells.bottom; z++)
			{
				water += pollutionGrids[1]->GetCellValue(x, z);
				air += pollutionGrids[0]->GetCellValue(x, z);
				radiation += sourceGrids[3]->GetCellValue(x, z);
				garbage += pollutionGrids[2]->GetCellValue(x, z) & 0x7fff;
			}
		}
		water /= 64u;
		air /= 64u;
		radiation /= 64u;
		garbage /= 64u;

		if (worstAir.value < air)
		{
			worstAir.value = air;
			worstAir.cellX = cells.left + 4;
			worstAir.cellZ = cells.top + 4;
		}
		if (worstWater.value < water)
		{
			worstWater.value = water;
			worstWater.cellX = cells.left + 4;
			worstWater.cellZ = cells.top + 4;
		}
		if (worstGarbage.value < garbage)
		{
			worstGarbage.value = garbage;
			worstGarbage.cellX = cells.left + 4;
			worstGarbage.cellZ = cells.top + 4;
		}

		float waterStrength = mpWPEffectAlphaCurve->GetOutputValue(water * (1.0f / 32767.0f));
		cISC4VisualEffect *&waterEffect = waterEffects[tractZ * tractColumns + tractX];
		if (waterStrength > 0.05f)
		{
			if (!waterEffect)
			{
				cS3DTransform transform;
				double rangeX = tractSizeX / 4;
				double rangeZ = tractSizeZ / 4;
				cS3DVector3 position;
				cISC4City *city = this->city;   // read before the random number is drawn, used after it
				double offsetX = gRandom_00B49BD0.RandomDoubleRangeUniform(-rangeX, rangeX);
				position.x = city->CellWidthX() * cells.left + offsetX;
				city = this->city;
				double offsetZ = gRandom_00B49BD0.RandomDoubleRangeUniform(-rangeZ, rangeZ);
				position.z = city->CellWidthZ() * cells.top + offsetZ;
				position.y = 0.0f;
				transform.SetPosition(position);
				effectsManager->CreateVisualEffect(0xa78747a, 1, &waterEffect);
				if (waterEffect)
				{
					waterEffect->SetSourceTransform(transform);
					waterEffect->SetFloatParams(3, &waterStrength, 1);
					waterEffect->Start(0);
				}
			}
			else
				waterEffect->SetFloatParams(3, &waterStrength, 1);
		}
		else if (waterEffect)
		{
			if (waterEffect->IsStarted())
				waterEffect->Stop(0);
			waterEffect->Release();
			waterEffect = 0;
		}

		float airStrength = mpAPEffectAlphaCurve->GetOutputValue(air * (1.0f / 32767.0f));
		cISC4VisualEffect *&airEffect = airEffects[tractZ * tractColumns + tractX];
		if (airStrength > 0.05f && showEffects)
		{
			if (!airEffect)
			{
				cS3DTransform transform;
				cS3DVector3 position;
				position.x = city->CellWidthX() * cells.left + tractSizeX / 2;
				position.z = city->CellWidthZ() * cells.top + tractSizeZ / 2;
				position.y = gTerrain_00B43CF4->GetAltitude(position.x, position.z);
				transform.SetPosition(position);
				effectsManager->CreateVisualEffect(0xa78747a, 2, &airEffect);
				if (airEffect)
				{
					airEffect->SetSourceTransform(transform);
					airEffect->SetFloatParams(2, &airStrength, 1);
					airEffect->Start(0);
				}
			}
			else
				airEffect->SetFloatParams(2, &airStrength, 1);
		}
		else if (airEffect)
		{
			if (airEffect->IsStarted())
				airEffect->Stop(0);
			airEffect->Release();
			airEffect = 0;
		}

		float radiationStrength = mpRPEffectAlphaCurve->GetOutputValue(radiation * (1.0f / 32767.0f));
		cISC4VisualEffect *&radiationEffect = radiationEffects[tractZ * tractColumns + tractX];
		if (radiationStrength > 0.05f && showEffects)
		{
			if (!radiationEffect)
			{
				cS3DTransform transform;
				cS3DVector3 position;
				position.x = city->CellWidthX() * cells.left + tractSizeX / 2;
				position.z = city->CellWidthZ() * cells.top + tractSizeZ / 2;
				position.y = gTerrain_00B43CF4->GetAltitude(position.x, position.z) + 3.0f;
				transform.SetPosition(position);
				effectsManager->CreateVisualEffect(0xa78747a, 3, &radiationEffect);
				if (radiationEffect)
				{
					radiationEffect->SetSourceTransform(transform);
					radiationEffect->SetFloatParams(2, &radiationStrength, 1);
					radiationEffect->Start(0);
				}
			}
			else
				radiationEffect->SetFloatParams(2, &radiationStrength, 1);
		}
		else if (radiationEffect)
		{
			if (radiationEffect->IsStarted())
				radiationEffect->Stop(0);
			radiationEffect->Release();
			radiationEffect = 0;
		}

		float garbageStrength = mpGPEffectAlphaCurve->GetOutputValue(garbage * (1.0f / 32767.0f));
		cISC4VisualEffect *&garbageEffect = garbageEffects[tractZ * tractColumns + tractX];
		if (garbageStrength > 0.05f && showEffects)
		{
			if (!garbageEffect)
			{
				cS3DTransform transform;
				cS3DVector3 position;
				position.x = city->CellWidthX() * cells.left + tractSizeX / 2;
				position.z = city->CellWidthZ() * cells.top + tractSizeZ / 2;
				position.y = gTerrain_00B43CF4->GetAltitude(position.x, position.z);
				transform.SetPosition(position);
				effectsManager->CreateVisualEffect(0xa78747a, 4, &garbageEffect);
				if (garbageEffect)
				{
					garbageEffect->SetSourceTransform(transform);
					garbageEffect->SetFloatParams(2, &garbageStrength, 1);
					garbageEffect->Start(0);
				}
			}
			else
				garbageEffect->SetFloatParams(2, &garbageStrength, 1);
		}
		else if (garbageEffect)
		{
			if (garbageEffect->IsStarted())
				garbageEffect->Stop(0);
			garbageEffect->Release();
			garbageEffect = 0;
		}
	}
}
#pragma code_seg()
