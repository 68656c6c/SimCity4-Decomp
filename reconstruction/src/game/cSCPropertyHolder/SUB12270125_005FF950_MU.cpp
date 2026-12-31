#include <vector>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZVariant.h"

// the property objects come from a block pool (as in the integrated 0x005FDFD0)
struct cPoolNode_005FF950 { cPoolNode_005FF950 *next; };
struct cPoolRing_005FF950 { int field_0x00, field_0x04; cPoolNode_005FF950 *freeList; int count; };
struct cBlockPool_005FF950
{
	int field_0x00;
	cPoolRing_005FF950 *ring;
	cPoolNode_005FF950 *TakeBlock();                        // 0x0090CF9A
};
extern cBlockPool_005FF950 DAT_00b0a9e8_005FF950;

class cISCProperty_005FF950 : public cIGZUnknown            // vtable 0x00AA6C54
{
public:
	virtual uint32_t GetPropertyID_005FF950() = 0;
	virtual void vfn_0x10_005FF950() = 0;
	virtual cRZVariant *GetPropertyValue() = 0;    // +0x14
	virtual void vfn_0x18_005FF950() = 0;
	virtual void vfn_0x1c_005FF950() = 0;
	virtual void vfn_0x20_005FF950() = 0;
	virtual void vfn_0x24_005FF950() = 0;
	virtual void vfn_0x28_005FF950() = 0;
	virtual void vfn_0x2c_005FF950() = 0;
};

class cSCBaseProperty_005FF950 : public cISCProperty_005FF950, public cRZVariant   // vtables 0x00AA6988, 0x00AA6788
{
public:
	cSCBaseProperty_005FF950(uint32_t id) : propertyID_005FF950(id) {}
	static void *operator new(size_t)
	{
		cPoolNode_005FF950 *node = DAT_00b0a9e8_005FF950.ring->freeList;
		if (node == 0)
			node = DAT_00b0a9e8_005FF950.TakeBlock();
		DAT_00b0a9e8_005FF950.ring->freeList = node->next;
		DAT_00b0a9e8_005FF950.ring->count++;
		return node;
	}
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual uint32_t GetPropertyID_005FF950();
	virtual void vfn_0x10_005FF950();
	virtual cRZVariant *GetPropertyValue();
	virtual void vfn_0x18_005FF950();
	virtual void vfn_0x1c_005FF950();
	virtual void vfn_0x20_005FF950();
	virtual void vfn_0x24_005FF950();
	virtual void vfn_0x28_005FF950();
	virtual void vfn_0x2c_005FF950();
private:
	uint32_t propertyID_005FF950;                           // +0x18
};

struct tPropertyEntry_005FF950
{
	uint32_t id;
	cRZAutoRefCount<cISCProperty_005FF950> property;

	tPropertyEntry_005FF950() {}
	tPropertyEntry_005FF950(const tPropertyEntry_005FF950 &other) : id(other.id), property(other.property.p) {}
	tPropertyEntry_005FF950 &operator=(const tPropertyEntry_005FF950 &other)
	{
		id = other.id;
		property = other.property.p;
		return *this;
	}
};
struct tPropertyEntryLess_005FF950
{
	bool operator()(const tPropertyEntry_005FF950 &a, const tPropertyEntry_005FF950 &b) const { return a.id < b.id; }
};

class cSCPropertyHolder_005FF950 : public cIGZUnknown
{
public:
	void AddProperty(uint32_t id, cIGZUnknown *value, bool unused);
private:
	uint32_t refCount;                             // +0x04
	std::vector<tPropertyEntry_005FF950> properties;        // +0x08, sorted by id
};

#pragma code_seg(".text$005FF950")
void cSCPropertyHolder_005FF950::AddProperty(uint32_t id, cIGZUnknown *value, bool unused)
{
	tPropertyEntry_005FF950 entry;
	entry.id = id;
	// (a named object: the binary passes it without writing it first, a temporary `tPropertyEntryLess_005FF950()` is zeroed)
	tPropertyEntryLess_005FF950 less;
	std::vector<tPropertyEntry_005FF950>::iterator last = properties.end();
	std::vector<tPropertyEntry_005FF950>::iterator it = std::lower_bound(properties.begin(), last, entry, less);
	if (it != last && it->id == id)
	{
		it->property->GetPropertyValue()->SetValUnknown(value);
		return;
	}
	entry.property = new cSCBaseProperty_005FF950(id);
	entry.property->GetPropertyValue()->SetValUnknown(value);
	properties.insert(it, entry);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
