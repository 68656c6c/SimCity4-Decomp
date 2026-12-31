#ifndef SC4_CSTESURFACEWATER_H
#define SC4_CSTESURFACEWATER_H

// cSTESurfaceWater: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISTESurfaceWater.h"

class cSTESurfaceWater : public cISTESurfaceWater, public cIGZSerializable, public cIGZMessageTarget2
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x0073CD50
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
