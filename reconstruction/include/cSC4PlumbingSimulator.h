#ifndef SC4_CSC4PLUMBINGSIMULATOR_H
#define SC4_CSC4PLUMBINGSIMULATOR_H

// cSC4PlumbingSimulator: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4PlumbingSimulator.h"

class cSC4PlumbingSimulator : public cISC4PlumbingSimulator, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006DA3C0
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
