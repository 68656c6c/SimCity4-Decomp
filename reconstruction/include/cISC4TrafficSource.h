#ifndef SC4_CISC4TRAFFICSOURCE_H
#define SC4_CISC4TRAFFICSOURCE_H
// cISC4TrafficSource: 6 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// Compared with the program: the tables 0x00AB1914 of cSC4Lot and 0x00AB1FA0 of cSC4NeighborConnection, which have this interface at +0x1c.
#include <list>
#include "cSC4TripData.h"
#include "gzcom.h"
#include "SC4Rect.h"

class cISC4TrafficSource : public cIGZUnknown
{
public:
	virtual std::list<cSC4TripData> *GetTripDataList() = 0;   // slot 3
	virtual void UpdateTrafficVolume() = 0;
	// Not a bool with an output argument, as gzcom-dll has it: 0x006C22D0 and 0x006D4820 return the address of the rectangle.
	virtual SC4Rect<int32_t> GetSourceCells() = 0;
};

#endif
