#ifndef SC4_CIGIMEXFILE_H
#define SC4_CIGIMEXFILE_H

#include "gzcom.h"

// a file (the original passes a cRZFile)
class cIGimexFile
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Open(uint32_t access, uint32_t create, uint32_t share);
	virtual bool IsOpen();
	virtual bool Close();
};

#endif
