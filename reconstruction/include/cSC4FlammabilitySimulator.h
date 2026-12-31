#ifndef SC4_CSC4FLAMMABILITYSIMULATOR_H
#define SC4_CSC4FLAMMABILITYSIMULATOR_H

// cSC4FlammabilitySimulator: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4FlammabilitySimulator.h"

class cSC4FlammabilitySimulator : public cISC4FlammabilitySimulator, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006AE390
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
