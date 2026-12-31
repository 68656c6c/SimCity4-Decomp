// flags: o1
// cGZPersistBinaryResource (inferred from Scion; vtable 0x00ADA4BC, interface
// cIGZPersistBinaryResource at +0x18 with vtable 0x00ADA4A4) and its factory
// cGZPersistBinaryResourceFactory (clsid 0x0A63DF8C, vtable 0x00ADA45C): a
// resource that is a plain byte buffer (type 0xCA63E2A3). Unlike Scion's, SetData
// returns a bool, and the base resource is 0x18 bytes.
#include <stddef.h>
#include <string.h>
#include "gzcom.h"
#include "cIGZPersistDBRecord.h"
#include "cIGZPersistDBSerialRecord.h"
#include "cIGZPersistResource.h"
#include "cIGZPersistResourceFactory.h"
#include "cGZPersistResourceKey.h"
#include "cRZCriticalSection.h"
#include "cGZPersistBinaryResource.h"

class cGZPersistResourceFactory : public cIGZPersistResourceFactory
{
public:
	cGZPersistResourceFactory();
	virtual ~cGZPersistResourceFactory();

	virtual bool CreateInstance(cIGZPersistDBRecord &record, uint32_t riid, void **ppvObj, uint32_t unknown1, cIGZUnknown *unknown2);
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool CreateInstance(uint32_t type, uint32_t iid, void **outPtr, uint32_t n3, cIGZUnknown *ptr2);
	virtual bool Read(cIGZPersistResource &resource, cIGZPersistDBRecord &record);
	virtual bool Write(const cIGZPersistResource &resource, cIGZPersistDBRecord &record);

protected:
	virtual bool CreateInstance(uint32_t type, uint32_t iid, void **outPtr) = 0;
	virtual bool CreateInstance(cIGZPersistDBRecord &record, uint32_t iid, void **outPtr);
	virtual bool SerialRead(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record) = 0;
	virtual bool SerialWrite(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record) = 0;

	uint32_t refCount;                     // +0x04
	cRZCriticalSection criticalSection;    // +0x08
};

class cGZPersistBinaryResourceFactory : public cGZPersistResourceFactory
{
public:
	cGZPersistBinaryResourceFactory();   // 0x00983E3B
	virtual ~cGZPersistBinaryResourceFactory() {}

protected:
	virtual bool CreateInstance(uint32_t type, uint32_t iid, void **outPtr);
	virtual bool SerialRead(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record);
	virtual bool SerialWrite(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record);
};

// (as Scion's, but constructed out of line from a raw pointer)
template <class T> class cRZAutoRefCountB
{
public:
	cRZAutoRefCountB(T *q);   // 0x0096E773
	T *operator->() const { return p; }
	T *p;
};

// Adds a reference to a new object and returns it; the caller releases it.
__forceinline cIGZUnknown *AddReference_0098402B(cIGZUnknown *object)
{
	cRZAutoRefCountB<cIGZUnknown> reference(object);
	return reference.p;
}

#pragma code_seg(".text$0098402B")
bool cGZPersistBinaryResourceFactory::CreateInstance(uint32_t type, uint32_t iid, void **outPtr)
{
	if (type == 0xCA63E2A3)
	{
		cIGZUnknown *p = AddReference_0098402B(static_cast<cGZPersistResourceImpl *>(new cGZPersistBinaryResource));
		bool r = p->QueryInterface(iid, outPtr);
		p->Release();
		return r;
	}
	return false;
}
#pragma code_seg()
