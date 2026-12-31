#ifndef SC4_CSTETERRAIN_H
#define SC4_CSTETERRAIN_H

// cSTETerrain: the class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers. Only the functions
// that a source here uses are declared.
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISTETerrain.h"

class cSTETerrain : public cISTETerrain, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x00741E90
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

#endif
