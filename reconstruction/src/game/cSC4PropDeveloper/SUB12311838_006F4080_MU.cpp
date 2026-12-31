#include <algorithm>
#include <list>
#include <new>
#include <vector>
#include "gzcom.h"
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cISC4Lot.h"
#include "cISC4LotConfiguration.h"
#include "cISC4LotManager.h"
#include "cISC4NetworkLot.h"
#include "cISC4NetworkLotManager.h"
#include "cISC4Occupant.h"
#include "cISC4PropManager.h"
#include "cISC4PropOccupant.h"
#include "cISCPropertyHolder.h"
#include "cRZRandom.h"
#include "cSC4LotConfigurationObject.h"
#include "cSCPropertyHelp.h"
#include "SC4Percentage.h"
#include "SC4Rect.h"

typedef std::vector<cSC4LotConfigurationObject> LotObjects;
typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > OccupantList;

// Rounds to nearest by adding 1.5 * 2^23 and reading the mantissa.
inline int RoundToInt(float value)
{
	float biased = value + 12582912.0f;
	return *reinterpret_cast<int *>(&biased) - 0x4b400000;
}
inline int FloorToInt(float value)
{
	int result = RoundToInt((float)(value - 0.5f));
	if (value == static_cast<float>(result + 1))
		result = result + 1;
	return result;
}

class cISC4PropRequester : public cIGZUnknown
{
public:
	virtual uint32_t GetRequestedShare(const SC4Rect<int32_t> &cells) = 0;                        // +0x0c
	virtual uint32_t vfn_0x10() = 0;
	virtual bool UsesCustomPropSelector() = 0;                                                // +0x14
	virtual uint32_t SelectProp(std::vector<uint32_t> &propTypes, int cellX, int cellZ) = 0;   // +0x18
};

// A place for an optional prop: a prop object of the lot configuration in one cell.
struct sPropPlace
{
	uint8_t cellX;
	uint8_t cellZ;
	const LotObjects *objects;
	int index;
	cISC4Occupant *prop;
	sPropPlace(uint8_t x, uint8_t z, const LotObjects *objects_, int index_, cISC4Occupant *prop_)
		: cellX(x), cellZ(z), objects(objects_), index(index_), prop(prop_) {}
};
typedef std::list<sPropPlace> PropPlaceList;

class cSC4PropDeveloper
{
public:
	void UpdateTract(int tractX, int tractZ);
	bool SelectAndCreateProp(sPropPlace *place, int requester);   // 0x006F1620

	uint8_t pad_0x000[0x38];
	cRZRandomSuper random;                           // +0x38
	bool field_0xa00;
	std::vector<cISC4PropRequester *> requesters;   // +0xa04
	cISC4LotManager *lotManager;                   // +0xa10
	cISC4PropManager *propManager;                 // +0xa14
	uint32_t field_0xa18;
	cISC4NetworkLotManager *networkLotManager;     // +0xa1c
};

// Brings the optional props of one 8 x 8 cell tract in line with what the prop
// requesters ask for: counts the places and the props already there, removes
// surplus props and creates missing ones at random places.
// Written from the binary only.
#pragma code_seg(".text$006F4080")
void cSC4PropDeveloper::UpdateTract(int tractX, int tractZ)
{
	int requesterCount = requesters.size();
	std::vector<PropPlaceList> placed;
	PropPlaceList noPlaces;
	placed.assign(requesterCount, noPlaces);
	PropPlaceList freePlaces;
	SC4Rect<int32_t> cells(tractX * 8, tractZ * 8, tractX * 8 + 7, tractZ * 8 + 7);
	std::vector<uint32_t> demands;
	std::vector<bool> hasDemand;
	uint32_t totalDemand = 0;
	demands.assign(requesterCount, 0);
	hasDemand.assign(requesterCount, false);
	for (int i = 0; i < requesterCount; ++i)
	{
		demands[i] = requesters[i]->GetRequestedShare(cells);
		hasDemand[i] = demands[i] > 0;
		totalDemand += demands[i];
	}

	float totalPercentage = 0.0f;
	int lotCells = 0;
	int placedTotal = 0;
	int placeTotal = 0;
	std::vector<uint32_t> placedCounts;
	placedCounts.assign(requesterCount, 0);
	std::vector<uint32_t> propTypes;
	propTypes.push_back(0);

	for (int x = cells.left; x <= cells.right; ++x)
	{
		for (int z = cells.top; z <= cells.bottom; ++z)
		{
			const LotObjects *objects;
			cISC4Lot *lot = lotManager->GetLot(x, z, true);
			if (lot)
			{
				if (!lot->IsInLivableState() || !lot->GetBuildingType(false))
					continue;
				++lotCells;
				totalPercentage += lot->GetOccupancy();
				cISC4LotConfiguration *configuration = lot->GetLotConfiguration();
				if (!configuration)
					continue;
				objects = configuration->GetLotConfigurationObjectArray();
			}
			else
			{
				cISC4NetworkLot *networkLot = networkLotManager->GetNetworkLot(x, z);
				if (!networkLot)
					continue;
				objects = networkLot->GetLotConfigurationObjectArray();
			}
			if (!objects)
				continue;

			int freeCount = 0;
			int placedCount = 0;
			int objectCount = objects->size();
			std::vector<bool> isFree;
			isFree.reserve(objectCount);
			isFree.assign(objectCount, false);
			for (int i = 0; i < objectCount; ++i)
			{
				const cSC4LotConfigurationObject &object = (*objects)[i];
				if (object.type == 1 && (object.levelOfDetail & 1))
				{
					isFree[i] = true;
					++freeCount;
				}
			}

			OccupantList props;
			if (lot)
				propManager->GetLotProps(reinterpret_cast<std::list<cISC4Occupant *> &>(props), lot);
			else
				propManager->GetStreetProps(reinterpret_cast<std::list<cISC4Occupant *> &>(props), x, z);
			for (OccupantList::iterator it = props.begin(), end = props.end(); it != end; ++it)
			{
				cISC4Occupant *prop = *it;
				uint32_t objectID;
				if (prop->GetLotTag(objectID))
				{
					bool found = false;
					int index;
					for (index = 0; index < objectCount; ++index)
					{
						if ((*objects)[index].objectID == objectID)
						{
							found = true;
							break;
						}
					}
					if (found)
					{
						if (isFree[index])
						{
							isFree[index] = false;
							--freeCount;
							bool keep = false;
							uint32_t requester;
							if (cSCPropertyHelp::GetPropertyValue(prop->AsPropertyHolder(), 0x89a1c16c, requester))
							{
								keep = true;
								if (requesters[requester]->UsesCustomPropSelector())
								{
									keep = false;
									cISC4PropOccupant *propOccupant;
									if (prop->QueryInterface(0xe9793a65, reinterpret_cast<void **>(&propOccupant)))
									{
										propTypes[0] = propOccupant->GetPropType();
										if (requesters[requester]->SelectProp(propTypes, x, z) == propTypes[0])
											keep = true;
										propOccupant->Release();
									}
								}
								if (keep)
								{
									prop->AddRef();
									placed[requester].push_back(sPropPlace(x, z, objects, index, prop));
									++placedCounts[requester];
								}
								else
								{
									propManager->RemovePropA(prop);
									isFree[index] = true;
									++freeCount;
								}
							}
							if (keep)
								++placedCount;
						}
					}
					else
					{
						--placedCount;
						prop->Release();
						continue;
					}
				}
				prop->Release();
			}

			for (int i = 0; i < objectCount; ++i)
			{
				if (isFree[i])
					freePlaces.push_back(sPropPlace(x, z, objects, i, 0));
			}
			placeTotal += placedCount + freeCount;
			placedTotal += placedCount;
		}
	}

	if (lotCells == 0)
	{
		for (int i = 0; i < requesterCount; ++i)
		{
			for (PropPlaceList::iterator it = placed[i].begin(), end = placed[i].end(); it != end; ++it)
				(*it).prop->Release();
		}
		return;
	}

	float averagePercentage = totalPercentage / lotCells;
	uint32_t wantedTotal = FloorToInt(averagePercentage * placeTotal);
	std::vector<uint32_t> wantedCounts(requesterCount);
	uint32_t share = wantedTotal / totalDemand;
	int remainder = wantedTotal % totalDemand;
	for (int i = 0; i < requesterCount; ++i)
		wantedCounts[i] = demands[i] * share;

	int next = 0;
	int extraCount = std::min<uint32_t>(totalDemand, remainder);
	for (int i = 0; i < extraCount; ++i)
	{
		do
		{
			if (next == requesterCount - 1)
				next = 0;
			else
				++next;
		} while (demands[next] == 0);
		--demands[next];
		++wantedCounts[next];
	}

	for (int i = 0; i < requesterCount; ++i)
	{
		// codegen-only: the value is not used. The binary reads placedCounts[i] a second time below; this read is inferred from that.
		int excess = placedCounts[i] - wantedCounts[i];
		if (wantedCounts[i] < placedCounts[i])
		{
			uint32_t skip = random.RandomSint32RangeUniform(0, placedCounts[i]);
			PropPlaceList::iterator it = placed[i].begin();
			for (; skip != 0; --skip)
				++it;
			sPropPlace place = *it;
			propManager->RemovePropA(place.prop);
			place.prop->Release();
			placed[i].erase(it);
			place.prop = 0;
			freePlaces.push_back(place);
			++placeTotal;
		}
	}

	int freeTotal = placeTotal - placedTotal;
	for (int i = 0; i < requesterCount; ++i)
	{
		if (wantedCounts[i] > placedCounts[i])
		{
			int missing = wantedCounts[i] - placedCounts[i];
			while (missing != 0 && freeTotal > 0)
			{
				uint32_t skip = random.RandomSint32RangeUniform(0, freeTotal);
				PropPlaceList::iterator it = freePlaces.begin();
				for (; skip != 0; --skip)
					++it;
				if (SelectAndCreateProp(&*it, i))
					--missing;
				freePlaces.erase(it);
				--freeTotal;
			}
		}
	}

	for (int i = 0; i < requesterCount; ++i)
	{
		for (PropPlaceList::iterator it = placed[i].begin(), end = placed[i].end(); it != end; ++it)
			(*it).prop->Release();
	}
}
#pragma code_seg()
