#ifndef SC4_CSC4NATION_H
#define SC4_CSC4NATION_H

// cSC4Nation: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cISC4Nation.h"

class cSC4Nation : public cISC4Nation, public cIGZMessageTarget2
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x00497220
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
