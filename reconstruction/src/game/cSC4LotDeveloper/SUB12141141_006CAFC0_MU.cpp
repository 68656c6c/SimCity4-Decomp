#include "cIGZVariant.h"
#include "cISC4Lot.h"
#include "cISC4TrafficSimulator.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cSC4LotDeveloper.h"

template <class T> class cISC4SimGrid
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0C();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual T GetCell(int x, int z);   // +0x1C
};

#pragma code_seg(".text$006CAFC0")
// False when the lot has failed this test too often. The failed tests are counted in the property 0x8999b10b of the lot, and a sign
// above the building (a zot prop) shows them: 6 without access; 7 when the trip length map has 0 for
// the cell, in state 3 after more than 2 failed tests.
bool cSC4LotDeveloper::TestTravel(cISC4Lot *lot, const cISC4BuildingOccupant::BuildingProfile &profile, int32_t cellX, int32_t cellZ)
{
	int32_t state = lot->GetState();
	bool hasAccess;
	char tripLength;
	const cISCProperty *property;
	cIGZVariant *value;
	if (state != 3 && state != 4 && state != 1)
	{
		goto pass;
	}
	{
		int32_t purpose = profile.purpose;
		tripLength = -1;
		if (purpose != 1)
		{
			if (purpose > 4 && purpose <= 8)
			{
				hasAccess = lot->HasOrganicRoadAccess(purpose);
			}
			else
			{
				float jobs[4];
				lot->GetJobs(jobs);
				if (lot->GetTravelJobs(1) > 0.0f || lot->GetTravelJobs(2) > 0.0f || lot->GetTravelJobs(3) > 0.0f)
				{
					hasAccess = lot->HasRoadAccess();
				}
				else
				{
					goto pass;
				}
			}
		}
		else
		{
			hasAccess = lot->HasRoadAccess() && lot->HasJobAccess();
			tripLength = mTrafficSimulator->GetTripLengthMap()->GetCell(cellX, cellZ);
		}
	}
	if (hasAccess && tripLength)
	{
		pass:
		property = lot->AsPropertyHolder()->GetProperty(0x8999b10b);
		if (property)
		{
			const_cast<cIGZVariant *>(property->GetPropertyValue())->SetValUint32(0);
		}
		RemoveBuildingZotProp(lot, 6);
		property = lot->AsPropertyHolder()->GetProperty(0xc999c45e);
		if (property)
		{
			value = const_cast<cIGZVariant *>(property->GetPropertyValue());
			uint32_t zot = value->AsUint32();
			if (zot == 7)
			{
				RemoveLotProps(lot, zot);
				value->SetValUint32(0);
			}
		}
		return true;
	}
	else
	{
		cISCPropertyHolder *properties = lot->AsPropertyHolder();
		property = properties->GetProperty(0x8999b10b);
		if (!property)
		{
			properties->AddProperty(0x8999b10b, static_cast<uint32_t>(0), false);
			property = properties->GetProperty(0x8999b10b);
		}
		cIGZVariant *failedTests = const_cast<cIGZVariant *>(property->GetPropertyValue());
		uint32_t count = failedTests->AsUint32() + 1;
		failedTests->SetValUint32(count);
		if (!hasAccess)
		{
			AddBuildingZotProp(lot, 0x107a0000, 6);
			return count <= 2;
		}
		if (state == 3)
		{
			if (count > 6)
			{
				AddBuildingZotProp(lot, 0x1c440000, 7);
				return false;
			}
			if (count > 2)
			{
				AddBuildingZotProp(lot, 0x1c440000, 7);
				return true;
			}
		}
		RemoveBuildingZotProp(lot, 6);
		property = lot->AsPropertyHolder()->GetProperty(0xc999c45e);
		if (property)
		{
			value = const_cast<cIGZVariant *>(property->GetPropertyValue());
			uint32_t zot = value->AsUint32();
			if (zot == 7)
			{
				RemoveLotProps(lot, zot);
				value->SetValUint32(0);
			}
		}
		return true;
	}
}
#pragma code_seg()
