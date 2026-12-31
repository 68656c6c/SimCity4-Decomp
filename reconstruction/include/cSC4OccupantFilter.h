#ifndef SC4_CSC4OCCUPANTFILTER_H
#define SC4_CSC4OCCUPANTFILTER_H

// cSC4OccupantFilter: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZSerializable.h"
#include "cISC4OccupantFilter.h"

class cSC4OccupantFilter : public cISC4OccupantFilter, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x005E95D0
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
