#ifndef SC4_CGZPERSISTRESOURCEIMPL_H
#define SC4_CGZPERSISTRESOURCEIMPL_H

#include "gzcom.h"
#include "cGZPersistResourceKey.h"

class cGZPersistResourceImpl : public cIGZUnknown
{
public:
	cGZPersistResourceImpl();    // 0x00975633
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x00975395
	virtual uint32_t AddRef();                                   // 0x009753B7
	virtual uint32_t Release();                                  // 0x009753C5
	virtual void GetKey(cGZPersistResourceKey *key);             // 0x009753EA
	virtual bool SetKey(const cGZPersistResourceKey &key);       // 0x00975402
	virtual bool Unused05();
	virtual bool Unused06();
	virtual bool Unused07();
	virtual bool Unused08();
	virtual bool Unused09();
	virtual bool SetInstance(uint32_t instance);                 // 0x0097541C
	virtual bool Unused11();
	virtual ~cGZPersistResourceImpl();   // 0x0097538E

	uint32_t refCount;      // +4
	uint32_t field8;                 // +8
	cGZPersistResourceKey key;       // +0xC
};

#endif
