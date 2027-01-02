#include "cSC4Lot.h"
#include "cIGZVariant.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4BuildingOccupant.h"
#include "cISC4DemandSimulator.h"
#include "cISC4Occupant.h"
#include "cISCProperty.h"
#include "cSC4LotDeveloper.h"

extern cISC4BuildingDevelopmentSimulator *DAT_00b43d68;
extern cISC4DemandSimulator *DAT_00b43d74;

#pragma code_seg(".text$006BF800")
// The jobs for the wealth types 1 to 3: from the population or, if the building type or its purpose is not known, from the properties of
// the building.
void cSC4Lot::GetJobs(float fJobs[]) const
{
	fJobs[1] = 0;
	fJobs[2] = 0;
	fJobs[3] = 0;
	uint32_t buildingType = GetBuildingType(true);
	if (buildingType)
	{
		cISC4BuildingDevelopmentSimulator *simulator = DAT_00b43d68;
		int32_t purpose = simulator->GetBuildingProfile(buildingType).purpose;
		if (purpose)
		{
			int32_t developerType = simulator->GetDeveloperType(purpose, mOccupantWealth);
			uint16_t population = GetPopulation(developerType);
			DAT_00b43d74->CalculateJobsPerUnitOfDemand(fJobs, developerType + 1, 0);
			float count = population;
			fJobs[1] *= count;
			fJobs[2] *= count;
			fJobs[3] *= count;
			return;
		}
	}
	cISC4BuildingOccupant *building = GetBuilding();
	cISCPropertyHolder *holder = 0;
	if (building)
	{
		holder = building->AsOccupant()->AsPropertyHolder();
	}
	else
	{
		if (mConfiguration)
			mConfiguration->GetID();
	}
	if (holder)
	{
		// The original calls the const GetPropertyValue() on a property that is not const.
		const cISCProperty *property = holder->GetProperty(0x27812841);
		if (property)
		{
			const cIGZVariant *value = property->GetPropertyValue();
			const uint32_t *pairs = value->RefUint32();   // demand number and amount in turn
			uint32_t count = value->GetCount();
			const cISCProperty *amountProperty = holder->GetProperty(0x27812843);
			const float *amounts = 0;
			if (amountProperty)
			{
				const cIGZVariant *amountValue = amountProperty->GetPropertyValue();
				amounts = amountValue->RefFloat32();
				amountValue->GetCount();
			}
			for (int32_t i = 0; i < count; i++)
			{
				uint32_t demand = pairs[i++];
				float amount = (float)pairs[i];
				if (amounts)
					amount = amounts[i / 2];
				switch (demand)
				{
				case 0x2010:
					fJobs[1] = amount;
					break;
				case 0x2020:
					fJobs[2] = amount;
					break;
				case 0x2030:
					fJobs[3] = amount;
					break;
				}
			}
		}
	}
}
#pragma code_seg()
