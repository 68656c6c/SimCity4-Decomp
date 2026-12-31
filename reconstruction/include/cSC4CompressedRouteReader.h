#ifndef SC4_CSC4COMPRESSEDROUTEREADER_H
#define SC4_CSC4COMPRESSEDROUTEREADER_H
// cSC4CompressedRouteReader: gives the cells of a route that cSC4PathFinder::GetCompressedRoute (0x006D7070) has packed. 0x18 bytes.
// Original names: the class, UncompressedData, SetData and GetNext (names/mac64_pairs.tsv). The names of the members are ours. The layout is
// that of 0x006D64B0 and 0x006D6510.
#include <vector>
#include "gzcom.h"

class cSC4CompressedRouteReader
{
public:
	struct UncompressedData   // 10 bytes
	{
		int16_t x, z;             // +0x00
		uint8_t travelType;       // +0x04
		uint8_t nextTravelType;   // +0x05, that of the following cell; at the end of the route its own
		uint8_t isStep;           // +0x06, 1: reached by a step from the cell before; 0: the first cell or a jump
		uint8_t entryEdge;        // +0x07, 0 west, 1 north, 2 east, 3 south; 0xff at the start of the route
		uint8_t exitEdge;         // +0x08, 0xff at its end
		uint8_t leavesStop;       // +0x09, 1: a jump from a cell with a stop or from outside the city (bit 7 that 0x006D7070 sets); not set for the first cell
	};

	void SetData(std::vector<uint8_t> *newRoute);   // 0x006D64B0
	bool GetNext(UncompressedData &data);           // 0x006D6510

private:
	std::vector<uint8_t> *route;   // +0x00
	const uint8_t *next;           // +0x04
	uint8_t stepsLeft;             // +0x08
	uint8_t stepIndex;             // +0x09
	uint8_t stepBits;              // +0x0a, four steps of two bits
	bool done;                     // +0x0b
	UncompressedData cell;         // +0x0c, the next cell that GetNext returns
};

#endif
