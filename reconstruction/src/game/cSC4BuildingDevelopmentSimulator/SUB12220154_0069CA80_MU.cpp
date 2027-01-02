#include <map>
#include <set>
#include <vector>
#include <hash_map>
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cIGZCOM.h"
#include "gzcom.h"
#include "cISC4AdviceSubject.h"
#include "cISC4Advisor.h"
#include "cISC4AdvisorSystem.h"
#include "cISC4City.h"
#include "cISC4Lot.h"
#include "cISC4LotConfiguration.h"
#include "cISC4Occupant.h"
#include "SC4Rect.h"
#include "cSC4BuildingDevelopmentSimulator.h"

// Map value of 0xB48584; copied by 0x4D1230.
struct sBuildingRecord_0069CA80
{
	int purpose;                            // +0x00
	int wealth;                             // +0x04
	short capacity;
	bool field_0x0a_0069CA80;
	std::vector<std::set<uint32_t> > sets;  // +0x0c, really maps from developer type to capacity, 0x0069B910
	bool field_0x18_0069CA80;
	int field_0x1c_0069CA80;
	int field_0x20[3];
	__int64 field_0x30_0069CA80, field_0x38_0069CA80;
	sBuildingRecord_0069CA80() : purpose(0), wealth(0), capacity(0), field_0x0a_0069CA80(false), field_0x18_0069CA80(false), field_0x1c_0069CA80(0), field_0x30_0069CA80(0), field_0x38_0069CA80(0)
	{
		field_0x20[2] = 0;
		field_0x20[1] = 0;
		field_0x20[0] = 0;
	}
	sBuildingRecord_0069CA80(const sBuildingRecord_0069CA80 &other);   // 0x4D1230
};
typedef std::hash_map<uint32_t, sBuildingRecord_0069CA80> BuildingRecordMap_0069CA80;
extern BuildingRecordMap_0069CA80 gBuildingRecords_0069CA80;   // 0xB48584
cIGZCOM *RZGetGZCOM_0069CA80();   // 0x90DDF1
extern cISC4City *gCity_0069CA80;   // 0xB43CEC

#pragma code_seg(".text$0069CA80")
void cSC4BuildingDevelopmentSimulator::DoBuildingChanged(cISC4Lot *lot, int32_t wealth, bool added)
{
	sBuildingRecord_0069CA80 &profile = gBuildingRecords_0069CA80[lot->GetBuildingType(false)];
	SC4Rect<int32_t> bounds;
	lot->GetBoundingRect(bounds);
	uint8_t key;
	if (added)
		key = static_cast<uint8_t>(profile.purpose * 4 + wealth + 1);
	else
		key = 0;
	std::vector<std::vector<uint8_t> > &grid = buildingMap->GetGridData();
	for (int x = bounds.left; x <= bounds.right; ++x)
	{
		for (int z = bounds.top; z <= bounds.bottom; ++z)
			grid[x][z] = key;
	}
	if (added && profile.purpose != 0 && profile.wealth == wealth)
	{
		cISC4LotConfiguration *configuration = lot->GetLotConfiguration();
		cISC4BuildingOccupant *building = lot->GetBuilding();
		if (configuration && building)
		{
			int32_t developerType = GetDeveloperType_Static(profile.purpose, profile.wealth);
			uint8_t stage = configuration->GetGrowthStage();
			if (stage > highestStages[developerType])
			{
				highestStages[developerType] = stage;
				cS3DVector3 position;
				building->AsOccupant()->GetPosition(&position);
				cISC4Advisor *advisor = gCity_0069CA80->GetAdvisorSystem()->GetAdvisor(0x17);
				cISC4City *city = gCity_0069CA80;
				cRZAutoRefCount<cISC4AdviceSubject> subject;
				RZGetGZCOM_0069CA80()->GetClassObject(0x6a26d049, 0x6a26d050, subject.AsPPVoid());
				subject->SetLocation(position.x / city->CellWidthX(), position.z / city->CellWidthZ());
				subject->SetObject(lot);
				subject->SetData1((static_cast<uint32_t>(stage) << 24) | developerType);
				advisor->PushEvent(0x4a64a9cc, 0);
			}
		}
	}
}
#pragma code_seg()
