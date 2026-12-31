#ifndef SC4_CSC4FLORASIMULATOR_H
#define SC4_CSC4FLORASIMULATOR_H

// cSC4FloraSimulator: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4FloraSimulator.h"

class cSC4FloraSimulator : public cISC4FloraSimulator, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006AFC90
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
