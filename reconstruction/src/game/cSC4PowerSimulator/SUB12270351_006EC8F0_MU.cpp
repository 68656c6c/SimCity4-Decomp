#include <list>
#include "cISC4City.h"
#include "cISC4Demolition.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"
#include "cISC4PollutionSimulator.h"
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cSC4PowerSimulator.h"
#include "cSC4ResponseCurve.h"
#include "cSCPropertyHelp.h"

typedef std::list<cRZAutoRefCount<cISC4Lot> > tLotList_006EC8F0;
extern cISC4City *gCity_00B43CEC;
extern cISC4LotManager *gLotManager_00B43D08;
extern cISC4PollutionSimulator *gPollutionSimulator_00B43D9C;
bool SendTrigger_006EC8F0(uint32_t id, int, int, int, int, cISC4Occupant *occupant);            // 0x005F98C0

#pragma code_seg(".text$006EC8F0")
void cSC4PowerSimulator::AgePowerPlant(cISC4Occupant *plant)
{
	float age = 0.0f;
	float agingRate = 0.0f;
	int capacity = 0;
	int output = 0;
	float maxAge = 99.0f;
	float explosionAge = 99.0f;
	uint32_t explosionFlags = 0;
	float load = 0.0f;
	const SC4Percentage *funding = departmentBudget->GetFundingPercentage();
	cISCPropertyHolder *properties = plant->AsPropertyHolder();
	cSCPropertyHelp::GetPropertyValue(properties, 0xc910b4cf, age);
	cSCPropertyHelp::GetPropertyValue(properties, 0xea1cf220, agingRate);
	cSCPropertyHelp::GetPropertyValue(properties, 0x27812852, capacity);
	cSCPropertyHelp::GetPropertyValue(properties, 0x08d9763d, output);
	cSCPropertyHelp::GetPropertyValue(properties, 0xea1cf221, maxAge);
	cSCPropertyHelp::GetPropertyValue(properties, 0xea1cf222, explosionAge);
	cSCPropertyHelp::GetPropertyValue(properties, 0x6a43150f, explosionFlags);
	capacity = static_cast<int>(capacity * GetCurrentPlantEfficiencyPercent(plant).value);
	if (capacity > 0 && output > 0)
		load = static_cast<float>(output) / capacity;
	const float fundingShare = funding->value;
	const float loadFactor = agingByLoadCurve.GetOutputValue(load);
	age += agingByFundingCurve.GetOutputValue(fundingShare) * loadFactor * agingRate;
	cSCPropertyHelp::SetPropertyValue(properties, 0xc910b4cf, age);
	if (load > 1.0f)
		overworkedPowerPlantCount++;
	if (age >= 0.8)
		agedPowerPlantCount++;
	if (age >= explosionAge || age >= maxAge)
	{
		cISC4LotManager *lotManager = gLotManager_00B43D08;
		cS3DVector3 position;
		int cellX, cellZ;
		plant->GetPosition(&position);
		gCity_00B43CEC->PositionToCell(position.x, position.z, cellX, cellZ);
		cISC4Lot *lot = lotManager->GetLot(cellX, cellZ, 0);
		if (lot)
		{
			if (age >= explosionAge && explosionFlags > 0)
			{
				tLotList_006EC8F0 lots;
				lots.push_front(lot);   // 0x00467A10
				demolition->DemolishLots(1, reinterpret_cast<const std::list<cISC4Lot *> &>(lots), 0, explosionFlags | 0x300, 0, 0, 0, 0);
				float radius = 0.0f;
				float amount = 0.0f;
				cSCPropertyHelp::GetPropertyValue(properties, 0xaa5c04c8, amount);
				cSCPropertyHelp::GetPropertyValue(properties, 0xaa5c04c5, radius);
				if (amount > 0.0f)
				{
					gPollutionSimulator_00B43D9C->AddRadiationToCity(position, radius, amount);
					uint32_t plantType;
					if (cSCPropertyHelp::GetPropertyValue(properties, 0x27812853, plantType) && plantType == 5)
						SendTrigger_006EC8F0(0xaa552f77, 0, 0, 0, 0, plant);
				}
			}
			else if (age >= maxAge)
			{
				distressedPowerPlantCount++;
				lot->SetCondition(2);
			}
		}
	}
}
#pragma code_seg()
