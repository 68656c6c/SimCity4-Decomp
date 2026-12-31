#ifndef SC4_CGZPERSISTBINARYRESOURCE_H
#define SC4_CGZPERSISTBINARYRESOURCE_H
// cGZPersistBinaryResource, from src/o1/cGZPersistBinaryResource/P_f60_binres.cpp
// Inferred from Scion, whose SetData differs (see the source).

#include "gzcom.h"
#include "cGZPersistResourceImpl.h"

class cIGZPersistBinaryResource : public cIGZUnknown
{
public:
	virtual bool SetData(void *data, uint32_t length) = 0;
	virtual void *GetData() const = 0;
	virtual uint32_t GetDataLength() const = 0;
};

class cGZPersistBinaryResource : public cGZPersistResourceImpl, public cIGZPersistBinaryResource
{
public:
	cGZPersistBinaryResource();   // 0x00983FE4
	virtual ~cGZPersistBinaryResource();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool SetData(void *newData, uint32_t newLength);
	virtual void *GetData() const;
	virtual uint32_t GetDataLength() const;

protected:
	void *data;                  // +0x1C
	uint32_t allocatedLength;    // +0x20
	uint32_t length;             // +0x24
};

#endif
