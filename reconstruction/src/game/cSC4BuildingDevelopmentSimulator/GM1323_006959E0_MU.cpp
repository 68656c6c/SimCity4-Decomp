#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cIGZVariant.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cISCResExemplar.h"
#include "cSCPropertyHelp.h"
#include "cSC4BuildingDevelopmentSimulator.h"

extern cIGZPersistResourceManager *DAT_00b43ca8;

#pragma code_seg(".text$006959E0")
void cSC4BuildingDevelopmentSimulator::ReadSimulatorTunableValues()
{
	cIGZPersistResourceManager *manager = DAT_00b43ca8;
	minConstructionResources = 100;
	maxConstructionResources = 2000;
	constructionResourcesPerDemand = 0.5f;
	uint32_t weightOffset = 10;
	cGZPersistResourceKey key(0x6534284a, 0xe7e2c2db, 0xe8da7677);
	cISCResExemplar *exemplar;
	if (manager->GetResource(key, 0xa52160f5, reinterpret_cast<void **>(&exemplar), 0, 0)) {
		cISCPropertyHolder *properties = exemplar->AsISCPropertyHolder();
		const cISCProperty *resourceLimits = properties->GetProperty(0x47e2c380);
		if (resourceLimits) {
			const uint32_t *limits = resourceLimits->GetPropertyValue()->RefUint32();
			minConstructionResources = limits[0];
			maxConstructionResources = limits[1];
		}
		cSCPropertyHelp::GetPropertyValue(properties, 0x47e2c381, constructionResourcesPerDemand);
		cSCPropertyHelp::GetPropertyValue(properties, 0x47e2c382, weightOffset);
		cSCPropertyHelp::GetPropertyValue(properties, 0x47e2c383, stagePopulationMultipliers);
		exemplar->Release();
	}
	developerWeightOffset = weightOffset;
}
#pragma code_seg()
