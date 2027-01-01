// flags: o1
// Abstract base (vtable 0x00AD21B8, inferred name cAdBase) and its concrete
// class cAdDerived (vtable 0x00AD2164). The base owns a std::map-like tree at
// +4, a reference count at +0x10, a default value at +0x14, a smart pointer at
// +0x18 (released by its destructor) and a cRZString at +0x1C. Names inferred.
#include <string>
#include "cRZString.h"
#include "cAdTree.h"
#include "cIFxAd.h"

struct cAdPair { cRZString key; int32_t value; cAdPair(const cRZString &k, int32_t v) : key(k, 0, (uint32_t)-1), value(v) {} };
template <class T> struct cAdSP { T *p; cAdSP() : p(0) {} ~cAdSP() { if (p) p->Release(); } };

class cAdBase
{
public:
	cAdBase();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool ShouldOutputLevel(const char *key, int32_t value);
	virtual bool Slot4(const char *key, int32_t value);
	virtual int32_t GetOutputLevel(const char *key);
	virtual bool Slot6(const char *key);
	virtual int32_t Slot7(uint32_t a) = 0;
	virtual void SetName(const char *key);
	virtual void Slot9(uint32_t a);
	virtual ~cAdBase();

protected:
	cAdTree tree;               // +4
	int32_t refCount;           // +0x10
	int32_t defaultValue;       // +0x14
	cAdSP<cIFxAd> ptr;          // +0x18
	cRZString name;             // +0x1C
};

class cAdDerived : public cAdBase
{
public:
	virtual int32_t Slot7(uint32_t a);
	virtual ~cAdDerived() {}
};

#pragma code_seg(".text$0093556E")
uint32_t cAdBase::Release()
{
	if (refCount > 1)
	{
		return --refCount;
	}
	delete this;
	return 0;
}

#pragma code_seg(".text$0093554C")
bool cAdBase::QueryInterface(uint32_t iid, void **outPtr)
{
	switch (iid)
	{
	case 1:
		*outPtr = this;
		AddRef();
		return true;
	case 0x49B84AFB:
		*outPtr = this;
		AddRef();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009356F1")
cAdBase::~cAdBase()
{
}

#pragma code_seg(".text$00935535")
bool cAdBase::ShouldOutputLevel(const char *key, int32_t value)
{
	return value < GetOutputLevel(key);
}

#pragma code_seg(".text$00935585")
int32_t cAdBase::GetOutputLevel(const char *key)
{
	if (key)
	{
		void *node;
		{
			cRZString s(key);
			node = tree.Find(s);
		}
		if (node != tree.header)
		{
			return *(int32_t *)((char *)node + 0x24);
		}
	}
	return defaultValue;
}

#pragma code_seg(".text$00935717")
void cAdBase::SetName(const char *key)
{
	name = cRZString(key);
}

#pragma code_seg(".text$0093574F")
cAdBase::cAdBase() : refCount(0), defaultValue(0x7FFFFFFF)
{
}

#pragma code_seg()
