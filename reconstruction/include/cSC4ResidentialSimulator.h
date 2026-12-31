#ifndef SC4_CSC4RESIDENTIALSIMULATOR_H
#define SC4_CSC4RESIDENTIALSIMULATOR_H

// cSC4ResidentialSimulator: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4ResidentialSimulator.h"

class cSC4ResidentialSimulator : public cISC4ResidentialSimulator, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006F6E60
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
