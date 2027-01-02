#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cISCResExemplar.h"
#include "cSC4FloraSimulator.h"
#include "cSCPropertyHelp.h"

extern cIGZPersistResourceManager *gResourceManager_00B43CA8;

#pragma code_seg(".text$006B00F0")
void cSC4FloraSimulator::ReadSimulatorTunableValues()
{
	float value;
	cISCResExemplar *exemplar;
	if (gResourceManager_00B43CA8->GetResource(cGZPersistResourceKey(0x6534284a, 0x7a4a8458, 0x1a2fdb6a), 0xa52160f5, (void **)&exemplar, 0, 0))
	{
		cISCPropertyHolder *properties = exemplar->AsISCPropertyHolder();
		if (cSCPropertyHelp::GetPropertyValue(properties, 0xc9dbdd00, value))
			removalDaysPerDay = 1.0f / value;
		cSCPropertyHelp::GetPropertyValue(properties, 0xc9dbdd01, removalsPerInterval);
		cSCPropertyHelp::GetPropertyValue(properties, 0x8761abd0, (int32_t &)updatePeriod);
		cSCPropertyHelp::GetPropertyValue(properties, 0x85489c7, (int32_t &)seedsPerMonth);
		if (cSCPropertyHelp::GetPropertyValue(properties, 0xc9dbdd02, value))
			elevationScale = 16.0f / value;
		tractsPerMonth = (uint32_t)(cellCountZ * cellCountX) / updatePeriod >> 2;
		// the property is for 1024 x 1024 metres
		uint32_t seeds = (uint32_t)((float)seedsPerMonth * citySizeX);
		seedsPerMonth = (uint32_t)((float)seeds * citySizeZ) >> 20;
		exemplar->Release();
	}
}
#pragma code_seg()
