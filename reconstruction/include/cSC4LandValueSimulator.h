#ifndef SC4_CSC4LANDVALUESIMULATOR_H
#define SC4_CSC4LANDVALUESIMULATOR_H

// cSC4LandValueSimulator: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4LandValueSimulator.h"

class cSC4LandValueSimulator : public cISC4LandValueSimulator, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006BD4C0
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
