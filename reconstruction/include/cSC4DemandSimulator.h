#ifndef SC4_CSC4DEMANDSIMULATOR_H
#define SC4_CSC4DEMANDSIMULATOR_H

// cSC4DemandSimulator: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4DemandSimulator.h"

class cSC4DemandSimulator : public cISC4DemandSimulator, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006A2310
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
