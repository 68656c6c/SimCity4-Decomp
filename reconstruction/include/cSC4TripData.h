#ifndef SC4_CSC4TRIPDATA_H
#define SC4_CSC4TRIPDATA_H
// cSC4TripData: one group of travellers of a lot or a neighbor connection, with the way there and back. 0x2c bytes.
// Original names: the class, Read and Write (names/mac64_pairs.tsv). The names of the members are ours. The order and the sizes are those in which
// 0x0070E160 reads them.
#include "cRouteSteps.h"
#include "gzcom.h"

class cIGZIStream;
class cIGZOStream;

class cSC4TripData
{
public:
	cSC4TripData() {}

	bool Read(cIGZIStream &stream);          // 0x0070E160
	bool Write(cIGZOStream &stream) const;   // 0x0070E0B0

	cRouteSteps route;         // +0x00, compressed: cSC4CompressedRouteReader reads it; copied by 0x00459E80
	cRouteSteps returnRoute;   // +0x0c, used when bit 0 of flags is clear (0x004C3860, 0x004C4AE0)
	uint32_t travellers;       // +0x18
	uint8_t wealth;            // +0x1c, 0 to 2: from the population groups 0x1010, 0x1020 and 0x1030 (0x006C27E0); 3: freight
	uint8_t strategy;          // +0x1d, travel strategy 0 to 2 (0x00718BB0); a travel type when bit 2 of flags is set (0x0070EC40)
	uint8_t flags;             // +0x1e, bit 0: one way (0x0070DD30), bit 1: not applied to the network (0x0071D920), bit 3: finished (0x0070F0A0)
	uint8_t state;             // 0: waiting for a search, 3: route found, 5: no route (0x0071D440)
	int16_t destinationX;      // +0x20
	int16_t destinationZ;
	float cost;                // +0x24
	uint32_t travelTypes;      // +0x28, one bit for each travel type (0x004CFB30); 0 in data of version 1
};

#endif
