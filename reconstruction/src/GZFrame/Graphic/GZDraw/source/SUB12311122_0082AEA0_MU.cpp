#include "cIGZBuffer.h"
#include "cRZRefCount.h"

class cIGZDrawContext;

// IID 0xAB300B2B
class cIGZDrawContextAsBuffer : public cIGZUnknown
{
public:
	virtual bool Init(cIGZDrawContext *context, cIGZBuffer *buffer) = 0;   // slot 3, 0x0082AF70
};

// A buffer whose drawing goes through a draw context. Constructor 0x0082B780.
class cGZDrawContextAsBuffer : public cIGZBuffer, public cRZRefCount, public cIGZDrawContextAsBuffer
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

private:
	cIGZDrawContext *context;   // +0x10
	cIGZBuffer *buffer;         // +0x14
};

#pragma code_seg(".text$0082AEA0")
bool cGZDrawContextAsBuffer::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid)
	{
	case 0xAB300B2B:
		*ppvObj = static_cast<cIGZDrawContextAsBuffer *>(this);
		break;
	case 0x20732180:
		*ppvObj = static_cast<cIGZBuffer *>(this);
		break;
	case 1:
		*ppvObj = static_cast<cIGZUnknown *>(static_cast<cIGZBuffer *>(this));
		break;
	default:
	{
		cIGZBuffer *target = buffer;
		if (target)
			return target->QueryInterface(riid, ppvObj);
		return false;
	}
	}
	AddRef();
	return true;
}
#pragma code_seg()
