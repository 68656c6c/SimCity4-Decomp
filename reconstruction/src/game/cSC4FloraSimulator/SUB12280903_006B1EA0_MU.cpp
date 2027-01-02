#include <stddef.h>
#include "cISC4FloraOccupant.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISC4Simulator.h"
#include "cISTETerrain.h"
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cSC4FloraSimulator.h"
#include "cSC4StaticFloraData.h"
#include "SC4Rect.h"

// cSC4FloraOccupant of the Mac build, 0x5c bytes, its bases and its memory. There is no shared header for it.
struct cSC4FloraOccupantBases_006B1EA0 : cISC4FloraOccupant, cISC4Occupant, cIGZSerializable {};
struct cSC4FloraOccupantObject_006B1EA0
{
	static void *operator new(size_t size);   // 0x00472960
	cSC4FloraOccupantObject_006B1EA0();   // 0x00472B30, the constructor
	char unknown_0x00[0x5c];
};

inline cSC4StaticFloraData *FindStaticFloraData(uint32_t type)
{
	std::map<uint32_t, cSC4StaticFloraData *>::iterator it = cSC4FloraSimulator::mFloraDataMap.find(type);
	return it != cSC4FloraSimulator::mFloraDataMap.end() ? it->second : 0;
}

#pragma code_seg(".text$006B1EA0")
cISC4Occupant *cSC4FloraSimulator::AddNewFloraOccupant(uint32_t type, float *position, bool isForced)
{
	cISC4Occupant *result = 0;
	cS3DVector3 &location = *reinterpret_cast<cS3DVector3 *>(position);
	if (!IsFloraTypeValid(type) && type != 0)
		goto done;	// the binary has a single return that reads the result variable
	if (type == 0)
	{
		float score;	// not used
		type = GetBestFloraTypeForLocation(location.x, location.z, score);
		if (type == 0)
			goto done;
	}
	if (!isForced)
	{
		// merges with the flora around the position as long as a larger type comes out of it
		std::map<uint32_t, cSC4StaticFloraData *>::iterator entry;
		while ((entry = mFloraDataMap.find(type)) != mFloraDataMap.end())
		{
			cSC4StaticFloraData *data = entry->second;
			SC4OccupantList occupants;
			int count = 1;
			float altitude = terrain->GetAltitude(location.x, location.z);
			cS3DVector3 low;
			cS3DVector3 high;
			low.x = location.x - data->mergeRadius;
			low.y = altitude - data->mergeHeight;
			low.z = location.z - data->mergeRadius;
			high.x = location.x + data->mergeRadius;
			high.y = altitude + data->mergeHeight;
			high.z = location.z + data->mergeRadius;
			occupantManager->GetOccupantsByBBox(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), &low.x, &high.x, 0x74758926, -1);
			SC4OccupantList::iterator it = occupants.begin();
			SC4OccupantList::iterator end = occupants.end();
			// twice the centre, as the sum of the corners below
			location.x *= 2.0f;
			location.y *= 2.0f;
			location.z *= 2.0f;
			for (; it != end; ++it)
			{
				cISC4Occupant *occupant = *it;
				cRZAutoRefCount<cISC4FloraOccupant> flora;
				if (occupant->QueryInterface(0xc83dd057, flora.AsPPVoid()))
				{
					uint32_t neighbourType = flora->GetFloraType();	// called before the first argument is pushed
					uint32_t mergedType = AdvanceClusterType(neighbourType, type);
					if (mergedType != 0)
					{
						occupant->GetBoundingBox(&low, &high);
						float scale = 0.5f / (count + 1);
						float sumX = location.x + (high.x + low.x);
						float sumZ = location.z + (high.z + low.z);
						if (LocationIsOKForNewFlora(mergedType, sumX * scale, sumZ * scale, occupant))
						{
							occupantManager->RemoveOccupant(occupant, true, 0);
							location.x = sumX;
							location.z = sumZ;
							type = mergedType;
							count++;
						}
					}
				}
				occupant->Release();
			}
			float scale = 0.5f / count;
			location.x *= scale;
			location.y = -1.0f;
			location.z *= scale;
			if (count <= 1)
				break;
		}
		if (!LocationIsOKForNewFlora(type, location.x, location.z, 0))
			goto done;
	}
	cSC4FloraOccupantBases_006B1EA0 *flora;
	flora = reinterpret_cast<cSC4FloraOccupantBases_006B1EA0 *>(new cSC4FloraOccupantObject_006B1EA0);
	static_cast<cISC4FloraOccupant *>(flora)->AddRef();
	flora->SetFloraType(type);
	flora->SetOrientation(random.RandomSint32RangeUniform(0, 4));
	if (location.y <= 0.0f)
	{
		float seaLevel = terrain->GetSeaLevel();
		cSC4StaticFloraData *data = FindStaticFloraData(type);
		location.y = lotManager->GetLotSavvyTerrainAltitude(location.x, location.z, 0);
		if (!data->isAquatic && location.y < seaLevel)
			location.y = seaLevel;
	}
	if (location.y >= 0.0f)
	{
		std::map<uint32_t, cSC4StaticFloraData *>::iterator entry = mFloraDataMap.find(type);
		if (entry != mFloraDataMap.end())
			flora->SetStaticFloraData(entry->second);
		flora->SetPosition(&location);
		flora->SetBirthDate(simulator->GetSimDateNumber());
		flora->SetLastSeedingDate(flora->GetBirthDate());
		flora->Init();
		if (AddNewFloraOccupant(flora))
		{
			result = flora->AsOccupant();
			if (result)
			{
				SC4Rect<int32_t> cells;
				result->GetBoundingCityCells(cells);
			}
		}
	}
	static_cast<cISC4FloraOccupant *>(flora)->Release();
done:
	return result;
}
#pragma code_seg()
