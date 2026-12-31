#ifndef SC4_CGZPERSISTRESOURCEIMPL_H
#define SC4_CGZPERSISTRESOURCEIMPL_H

#include "gzcom.h"
#include "cGZPersistResourceKey.h"
#include "cIGZPersistResource.h"

class cGZPersistResourceImpl : public cIGZPersistResource
{
public:
	cGZPersistResourceImpl();   // 0x00975633
	virtual ~cGZPersistResourceImpl();   // 0x0097538E

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x00975395
	virtual uint32_t AddRef();   // 0x009753B7
	virtual uint32_t Release();   // 0x009753C5

	virtual cGZPersistResourceKey GetKey() const;   // 0x009753EA
	virtual bool SetKey(const cGZPersistResourceKey &key);   // 0x00975402
	virtual uint32_t GetType() const;
	virtual uint32_t GetGroup() const;
	virtual uint32_t GetInstance() const;
	virtual bool SetType(uint32_t value);
	virtual bool SetGroup(uint32_t value);
	virtual bool SetInstance(uint32_t value);   // 0x0097541C
	virtual uint32_t GetRefCount() const;

	uint32_t refCount;      // +4
	uint32_t field8;                 // +8
	cGZPersistResourceKey key;       // +0xC
};

#endif
