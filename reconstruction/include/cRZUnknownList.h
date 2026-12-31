#ifndef SC4_CRZUNKNOWNLIST_H
#define SC4_CRZUNKNOWNLIST_H

// cRZUnknownList (0xc bytes, vtable 0x00ACE650; the class name is inferred): the framework's list of counted cIGZUnknown pointers.
// The bodies are in src/o1/cRZUnknownList/RZUnknownList.cpp; the constructor is 0x0090DC0F.
#include <list>
#include "cIGZUnknownList.h"
#include "cRZAutoRefCount.h"

class cRZUnknownList : public cIGZUnknownList
{
public:
	cRZUnknownList();
	virtual ~cRZUnknownList();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual uint32_t GetSize();
	virtual bool GetElement(uint32_t index, uint32_t iid, void **outPtr);
	virtual bool EnumElements(cIGZUnknown &enumerator, cIGZUnknown *context, uint32_t iid);
	virtual bool Push_Front(cIGZUnknown *element);
	virtual bool Push_Front(const cIGZUnknownList &list);
	virtual bool Push_Back(cIGZUnknown *element);
	virtual bool Push_Back(const cIGZUnknownList &list);
	virtual bool Peek_Front(uint32_t iid, void **outPtr);
	virtual bool Peek_Back(uint32_t iid, void **outPtr);
	virtual bool Pop_Front(uint32_t iid, void **outPtr);
	virtual bool Pop_Back(uint32_t iid, void **outPtr);
	virtual bool Clear();
	virtual bool CopyFrom(const cIGZUnknownList &list);
	virtual bool CreateClone(cIGZUnknownList **outList);
	virtual bool ConstEnumElements(cIGZUnknownEnumerator &enumerator, cIGZUnknown *context, uint32_t iid);

protected:
	typedef std::list<cRZAutoRefCount<cIGZUnknown> > List;
	List elements;      // +0x04
	uint32_t refCount;  // +0x08
};

#endif
