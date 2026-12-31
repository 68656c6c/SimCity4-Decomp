#ifndef SC4_CSC43DRENDER_H
#define SC4_CSC43DRENDER_H

// cSC43DRender: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC43DRender.h"

class cSC43DRender : public cISC43DRender, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x007C1890
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
