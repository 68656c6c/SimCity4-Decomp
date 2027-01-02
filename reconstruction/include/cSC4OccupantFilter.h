#ifndef SC4_CSC4OCCUPANTFILTER_H
#define SC4_CSC4OCCUPANTFILTER_H

// cSC4OccupantFilter: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include <stddef.h>
#include <hash_set>
#include "cIGZSerializable.h"
#include "cISC4OccupantFilter.h"

class cSC4OccupantFilter : public cISC4OccupantFilter, public cIGZSerializable
{
public:
	cSC4OccupantFilter();   // 0x005EA080
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x005E95D0
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	uint32_t refCount;   // +0x08
};

// Lets the occupants of certain types through. Name of the Mac build, 0x20 bytes (0x00493EF0 allocates it), class
// table 0x00A8EE38; IsOccupantTypeIncluded() at 0x00493700 does the work.
class cSC4OccupantTypesFilterHashed : public cSC4OccupantFilter
{
public:
	std::hash_set<unsigned long> types;   // +0x0C
};

// Lets the occupants through whose models are not there yet for a zoom and a rotation (0x004967E0). Name of the Mac build, 0x10 bytes.
class cSC4ZoomRotationModelChangeOccupantFilter : public cSC4OccupantFilter
{
public:
	cSC4ZoomRotationModelChangeOccupantFilter();   // 0x00496790
	void SetZoomAndRotation(int32_t zoom, int32_t rotation);   // 0x004967B0
	virtual bool IsOccupantIncluded(cISC4Occupant *occupant);   // 0x004967E0

	uint32_t flags;   // +0x0C, a bit for the zoom from bit 2 and one for the rotation from bit 7, like the flags of the models
};

struct cSC4OccupantFilterLayout
{
	typedef char HashedSize[sizeof(cSC4OccupantTypesFilterHashed) == 0x20 ? 1 : -1];
	typedef char ZoomRotationSize[sizeof(cSC4ZoomRotationModelChangeOccupantFilter) == 0x10 ? 1 : -1];
};

#endif
