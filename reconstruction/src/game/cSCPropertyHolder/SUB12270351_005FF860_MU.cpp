#include <vector>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZVariant.h"

// the property objects come from a block pool (as in the integrated 0x005FDFD0)
struct cPoolNode_005FF860 { cPoolNode_005FF860 *next; };
struct cPoolRing_005FF860 { int field_0x00, field_0x04; cPoolNode_005FF860 *freeList; int count; };
struct cBlockPool_005FF860
{
	int field_0x00;
	cPoolRing_005FF860 *ring;
	cPoolNode_005FF860 *TakeBlock();                        // 0x0090CF9A
};
extern cBlockPool_005FF860 DAT_00b0a9e8_005FF860;

class cIGZString;

class cISCProperty_005FF860 : public cIGZUnknown            // vtable 0x00AA6C54
{
public:
	virtual uint32_t GetPropertyID_005FF860() = 0;
	virtual void vfn_0x10_005FF860() = 0;
	virtual cRZVariant *GetPropertyValue() = 0;    // +0x14
	virtual void vfn_0x18_005FF860() = 0;
	virtual void vfn_0x1c_005FF860() = 0;
	virtual void vfn_0x20_005FF860() = 0;
	virtual void vfn_0x24_005FF860() = 0;
	virtual void vfn_0x28_005FF860() = 0;
	virtual void vfn_0x2c_005FF860() = 0;
};

class cSCBaseProperty_005FF860 : public cISCProperty_005FF860, public cRZVariant   // vtables 0x00AA6988, 0x00AA6788
{
public:
	cSCBaseProperty_005FF860(uint32_t id) : propertyID_005FF860(id) {}
	static void *operator new(size_t)
	{
		cPoolNode_005FF860 *node = DAT_00b0a9e8_005FF860.ring->freeList;
		if (node == 0)
			node = DAT_00b0a9e8_005FF860.TakeBlock();
		DAT_00b0a9e8_005FF860.ring->freeList = node->next;
		DAT_00b0a9e8_005FF860.ring->count++;
		return node;
	}
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual uint32_t GetPropertyID_005FF860();
	virtual void vfn_0x10_005FF860();
	virtual cRZVariant *GetPropertyValue();
	virtual void vfn_0x18_005FF860();
	virtual void vfn_0x1c_005FF860();
	virtual void vfn_0x20_005FF860();
	virtual void vfn_0x24_005FF860();
	virtual void vfn_0x28_005FF860();
	virtual void vfn_0x2c_005FF860();
private:
	uint32_t propertyID_005FF860;                           // +0x18
};

struct tPropertyEntry_005FF860
{
	uint32_t id;
	cRZAutoRefCount<cISCProperty_005FF860> property;

	tPropertyEntry_005FF860() {}
	tPropertyEntry_005FF860(const tPropertyEntry_005FF860 &other) : id(other.id), property(other.property.p) {}
	tPropertyEntry_005FF860 &operator=(const tPropertyEntry_005FF860 &other)
	{
		id = other.id;
		property = other.property.p;
		return *this;
	}
};
struct tPropertyEntryLess_005FF860
{
	bool operator()(const tPropertyEntry_005FF860 &a, const tPropertyEntry_005FF860 &b) const { return a.id < b.id; }
};

class cSCPropertyHolder_005FF860 : public cIGZUnknown
{
public:
	void AddProperty(uint32_t id, const cIGZString &value, bool unused);
private:
	uint32_t refCount;                             // +0x04
	std::vector<tPropertyEntry_005FF860> properties;        // +0x08, sorted by id
};

#pragma code_seg(".text$005FF860")
void cSCPropertyHolder_005FF860::AddProperty(uint32_t id, const cIGZString &value, bool unused)
{
	tPropertyEntry_005FF860 entry;
	entry.id = id;
	// (a named object: the binary passes it without writing it first, a temporary `tPropertyEntryLess_005FF860()` is zeroed)
	tPropertyEntryLess_005FF860 less;
	std::vector<tPropertyEntry_005FF860>::iterator last = properties.end();
	std::vector<tPropertyEntry_005FF860>::iterator it = std::lower_bound(properties.begin(), last, entry, less);
	if (it != last && it->id == id)
	{
		it->property->GetPropertyValue()->SetValString(value);
		return;
	}
	entry.property = new cSCBaseProperty_005FF860(id);
	entry.property->GetPropertyValue()->SetValString(value);
	properties.insert(it, entry);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
