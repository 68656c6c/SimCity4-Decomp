#ifndef SC4_CSC4TRAFFICSIMULATOR_H
#define SC4_CSC4TRAFFICSIMULATOR_H

// cSC4TrafficSimulator: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4TrafficSimulator.h"

class cSC4TrafficSimulator : public cISC4TrafficSimulator, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x0070D7E0
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
