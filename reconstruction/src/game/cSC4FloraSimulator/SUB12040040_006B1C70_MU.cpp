#include "cISC4City.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISTETerrain.h"
#include "cS3DVector3.h"
#include "cSC4FloraSimulator.h"
#include "cSC4StaticFloraData.h"

extern cISC4City *gCity_00B43CEC;
extern float gZero_00B49040;   // 0.0f, perhaps nS3D::k_zero (a candidate in names/mac64_variables.tsv)
bool BoundingBoxesIntersect(const cS3DVector3 &low1, const cS3DVector3 &high1, const cS3DVector3 &low2, const cS3DVector3 &high2, int unknown5, int unknown6);   // 0x005D6D80

// The constructor is called here with no argument; that of the list itself would get its allocator.
class OccupantList_006B1C70 : public SC4OccupantList
{
public:
	OccupantList_006B1C70();   // 0x00414270
};

__forceinline cSC4StaticFloraData *FindStaticFloraData(uint32_t type)
{
	std::map<uint32_t, cSC4StaticFloraData *>::iterator it = cSC4FloraSimulator::mFloraDataMap.find(type);
	if (it != cSC4FloraSimulator::mFloraDataMap.end())
		return it->second;
	return 0;
}

#pragma code_seg(".text$006B1C70")
bool cSC4FloraSimulator::LocationIsOKForNewFlora(uint32_t type, float x, float z, cISC4Occupant *ignoredOccupant)
{
	bool isOK = false;
	cSC4StaticFloraData *data = FindStaticFloraData(type);
	if (data)
	{
		bool isOnLot = false;
		float altitude = lotManager->GetLotSavvyTerrainAltitude(x, z, &isOnLot);
		float seaLevel = terrain->GetSeaLevel();
		if (isOnLot)
			isOK = true;
		else if (altitude >= seaLevel || data->isAquatic)
		{
			cS3DVector3 normal(gZero_00B49040);
			terrain->GetFaceNormal(x, z, normal);
			if (1.0f - data->maxSlope < normal.y)
				isOK = true;
		}
		if (isOK)
		{
			cS3DVector3 low, high;
			float radius = data->radius;
			low.x = x - radius;
			low.y = altitude - 16.0f;
			low.z = z - radius;
			high.x = x + radius;
			high.y = altitude + data->height;
			high.z = radius + z;
			if (low.x < 0.0f || low.z < 0.0f || gCity_00B43CEC->SizeX() < high.x || gCity_00B43CEC->SizeZ() < high.z)
				return false;
			OccupantList_006B1C70 occupants;
			occupantManager->GetOccupantsByBBox(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), &low.x, &high.x, blockingFilter, -1);
			SC4OccupantList::iterator end = occupants.end();
			for (SC4OccupantList::iterator it = occupants.begin(); it != end; ++it)
			{
				cISC4Occupant *occupant = *it;
				if (isOK && occupant != ignoredOccupant)
				{
					cS3DVector3 occupantLow, occupantHigh;
					occupant->GetBoundingBox(&occupantLow, &occupantHigh);
					if (BoundingBoxesIntersect(low, high, occupantLow, occupantHigh, 0, 0))
						isOK = false;
				}
				occupant->Release();
			}
		}
	}
	return isOK;
}
#pragma code_seg()
