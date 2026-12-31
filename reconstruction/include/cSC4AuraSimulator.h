#ifndef SC4_CSC4AURASIMULATOR_H
#define SC4_CSC4AURASIMULATOR_H

// cSC4AuraSimulator: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4AuraSimulator.h"

class cSC4AuraSimulator : public cISC4AuraSimulator, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x0068B9C0
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
