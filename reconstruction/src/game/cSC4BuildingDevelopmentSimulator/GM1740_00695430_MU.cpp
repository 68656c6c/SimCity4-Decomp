#include "cISC4LandValueSimulator.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cISC4PowerSimulator.h"
#include "cISC4ZoneManager.h"
#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$00695430")
bool cSC4BuildingDevelopmentSimulator::IsSuitableForConstruction(const ConstructionProfile &profile, int32_t &reasonForFailure) const
{
	char zoneType = zoneManager->GetZoneType(profile.cellX, profile.cellZ);   // only the low byte counts here
	if (!BuildingFitsInZone(profile.zoneType, zoneType)) {
		reasonForFailure = 0;
		return false;
	}
	cISC4Lot *lot = lotManager->GetLot(profile.cellX, profile.cellZ, true);
	if (!lot) {
		reasonForFailure = 3;
		return false;
	}
	if (!cheatIgnorePower) {
		if (!powerSimulator->GetSupplyValue(profile.cellX, profile.cellZ)) {
			reasonForFailure = 5;
			return false;
		}
	}
	if (profile.minLandValue == 0 && profile.maxLandValue == 0) {
		int32_t landValueType = landValueSimulator->GetLandValueType(profile.cellX, profile.cellZ);
		if (profile.zoneType != 7 && profile.zoneType != 8 && profile.zoneType != 9 && landValueType != profile.wealth) {
			reasonForFailure = 2;
			return false;
		}
	} else {
		int landValue = landValueSimulator->GetLandValue(profile.cellX, profile.cellZ);
		if (landValue < profile.minLandValue || landValue > profile.maxLandValue) {
			reasonForFailure = 1;
			return false;
		}
	}
	if (lot->GetState() != 1) {
		reasonForFailure = 4;
		return false;
	}
	return true;
}
#pragma code_seg()
