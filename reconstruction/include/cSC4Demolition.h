#ifndef SC4_CSC4DEMOLITION_H
#define SC4_CSC4DEMOLITION_H

// cSC4Demolition: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4Demolition.h"

class cSC4Demolition : public cISC4Demolition, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x004664B0
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
