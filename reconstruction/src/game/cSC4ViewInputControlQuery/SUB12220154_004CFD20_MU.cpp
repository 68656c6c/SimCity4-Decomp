#include <list>
#include <string>
#include <new>
#include <stddef.h>
#include <string.h>
#include "cRZString.h"
#include "cSLString.h"
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cISC4Lot.h"
#include "cISC4NeighborConnection.h"
#include "cISC4TrafficSource.h"

cIGZString &FormatString_004CFD20(cIGZString &out, const char *format, ...);   // 0x90F574

struct LotNode_004CFD20 { LotNode_004CFD20 *next, *prev; cISC4Lot *lot; };
struct LotIterator_004CFD20   // a position in a list plus the list it runs over
{
	LotNode_004CFD20 *position;
	LotNode_004CFD20 **list;
	bool More() const { return list && position != *list; }
	cISC4Lot *Next() { LotNode_004CFD20 *node = position; position = node->next; return node->lot; }
};
struct cISC4PathOccupantManager_004CFD20
{
	virtual void vfn_0x00_004CFD20(); virtual void vfn_0x04_004CFD20(); virtual void vfn_0x08_004CFD20(); virtual void vfn_0x0c_004CFD20(); virtual void vfn_0x10_004CFD20(); virtual void vfn_0x14_004CFD20(); virtual void vfn_0x18_004CFD20(); virtual void vfn_0x1c_004CFD20();
	virtual void vfn_0x20_004CFD20(); virtual void vfn_0x24_004CFD20(); virtual void vfn_0x28_004CFD20(); virtual void vfn_0x2c_004CFD20(); virtual void vfn_0x30_004CFD20(); virtual void vfn_0x34_004CFD20(); virtual void vfn_0x38_004CFD20();
	virtual LotIterator_004CFD20 *GetLots();        // +0x3c
};
typedef std::list<cRZAutoRefCount<cISC4NeighborConnection>, cGZAllocatorServiceSTLAllocator<cRZAutoRefCount<cISC4NeighborConnection> > > ConnectionList_004CFD20;
struct cISC4NeighborOccupantManager_004CFD20
{
	virtual void vfn_0x00_004CFD20(); virtual void vfn_0x04_004CFD20(); virtual void vfn_0x08_004CFD20(); virtual void vfn_0x0c_004CFD20(); virtual void vfn_0x10_004CFD20(); virtual void vfn_0x14_004CFD20(); virtual void vfn_0x18_004CFD20(); virtual void vfn_0x1c_004CFD20();
	virtual void vfn_0x20_004CFD20(); virtual void vfn_0x24_004CFD20(); virtual void vfn_0x28_004CFD20(); virtual void vfn_0x2c_004CFD20(); virtual void vfn_0x30_004CFD20(); virtual void vfn_0x34_004CFD20(); virtual void vfn_0x38_004CFD20(); virtual void vfn_0x3c_004CFD20();
	virtual void GetAllConnections(ConnectionList_004CFD20 *list);   // +0x40
};
extern cISC4PathOccupantManager_004CFD20 *DAT_00b43d08_004CFD20;
extern cISC4NeighborOccupantManager_004CFD20 *DAT_00b43d8c_004CFD20;
extern uint32_t gTravelTypeNameIds_004CFD20[9];   // 0xB09604

class cSC4ViewInputControlQuery_004CFD20
{
public:
	void CalculateTripVolumeFromTrafficPaths(const SC4Rect<int32_t> *cells, cRZString *text, bool all);
	bool DoesRouteCrossCell(cSC4TripData &trip, const SC4Rect<int32_t> &cells, bool all);   // 0x4C4AE0
	uint32_t GetRouteTravelTypes(cSC4TripData &trip, bool all);   // 0x4C3860
	__forceinline void AddTrips(cISC4TrafficSource *source, const SC4Rect<int32_t> *cells, bool all, uint32_t *trips);
};
__forceinline void cSC4ViewInputControlQuery_004CFD20::AddTrips(cISC4TrafficSource *source, const SC4Rect<int32_t> *cells, bool all, uint32_t *trips)
{
	std::list<cSC4TripData> *tripData = source->GetTripDataList();
	std::list<cSC4TripData>::iterator end = tripData->end();
	std::list<cSC4TripData>::iterator it = tripData->begin();
	source->GetSourceCells();
	bool inside = false;
	if (cells->Intersects(source->GetSourceCells()))
		inside = true;
	for (; it != end; ++it)
	{
		cSC4TripData &trip = *it;
		if ((trip.flags & 8) && !(trip.flags & 2))
		{
			if (inside || DoesRouteCrossCell(trip, *cells, all))
			{
				uint32_t mask = GetRouteTravelTypes(trip, all);
				if (mask & 0x1cc)
					mask &= ~1u;
				for (int i = 0; i < 9; i++)
				{
					if (mask & (1 << i))
						trips[i] += trip.travellers;
				}
			}
		}
	}
}
#pragma code_seg(".text$004CFD20")
void cSC4ViewInputControlQuery_004CFD20::CalculateTripVolumeFromTrafficPaths(const SC4Rect<int32_t> *cells, cRZString *text, bool all)
{
	uint32_t trips[9];
	memset(trips, 0, sizeof(trips));
	LotIterator_004CFD20 *position = DAT_00b43d08_004CFD20->GetLots();
	while (position->More())
	{
		cISC4TrafficSource *source = position->Next()->AsTrafficSource();
		if (source)
			AddTrips(source, cells, all, trips);
	}
	ConnectionList_004CFD20 connections;
	DAT_00b43d8c_004CFD20->GetAllConnections(&connections);
	ConnectionList_004CFD20::iterator it = connections.begin();
	ConnectionList_004CFD20::iterator end = connections.end();
	for (; it != end; ++it)
	{
		cISC4TrafficSource *source = (*it)->AsTrafficSource();
		if (source)
			AddTrips(source, cells, all, trips);
	}
	for (int i = 0; i < 9; i++)
	{
		uint32_t count = trips[i];
		if (count > 0)
		{
			cRZString line;
			if (!text->empty())
				text->append("\n");
			FormatString_004CFD20(line, "%s: %d", cSLString(0xea5524eb, gTravelTypeNameIds_004CFD20[i], true).Data(), count);
			text->append(line);
		}
	}
	if (text->empty())
		text->std::string::operator=(cSLString(0xea5524eb, 0x2baab5c0, true));
}
#pragma code_seg()
