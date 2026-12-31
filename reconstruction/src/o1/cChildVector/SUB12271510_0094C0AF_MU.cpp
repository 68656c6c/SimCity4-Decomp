// flags: o1
// cClass5A354595_0094C0AF (name not known; class ID 0x5A354595, 0x24 bytes): a container of child objects (interface pointers
// in a vector with a custom allocator at +8, reference count at +0x20) that forwards calls to its children. Two
// interface bases: the container interface (primary, vtable 0x00AD5248) and a child-notification interface at +4
// (vtable 0x00AD5234). Names are inferred.
#include "gzcom.h"
#include "cChildVector.h"

struct cPoint_0094C0AF { int x; int y; };


// (the two interfaces have their own all-pure vtables, 0x00AD51F0 and 0x00AD5220, stored first by the constructor)
class cIChildContainer_0094C0AF : public cIGZUnknown
{
public:
	virtual void *GetItems_0094C0AF() = 0;
	virtual bool Add(cIGZUnknown *child) = 0;
	virtual cIGZUnknown *FindById_0094C0AF(uint32_t id) = 0;
	virtual cIGZUnknown *At(uint32_t index) = 0;
	virtual uint32_t ValueById_0094C0AF(uint32_t id) = 0;
	virtual uint32_t ValueAt_0094C0AF(uint32_t index) = 0;
	virtual void ForEach_0094C0AF(uint32_t arg) = 0;
	virtual uint32_t Count_0094C0AF() = 0;
	virtual bool Broadcast_0094C0AF(uint32_t iid, uint32_t arg) = 0;
};
class cIChildNotify_0094C0AF : public cIGZUnknown
{
public:
	virtual bool HandleAll_0094C0AF(uint32_t arg) = 0;
	virtual bool HitTest(const cPoint_0094C0AF *p, uint32_t arg) = 0;
};

// (the child vector and the reference count are bases: the constructor 0x0094C0AF sets both between the interface
// vtables and the vtables of the class itself)
struct cChildList_0094C0AF
{
	cChildVector items;
};

struct cRefCounted_0094C0AF
{
	cRefCounted_0094C0AF() : refCount(0) {}
	uint32_t refCount;
};

class cClass5A354595_0094C0AF : public cIChildContainer_0094C0AF, public cIChildNotify_0094C0AF, protected cChildList_0094C0AF, protected cRefCounted_0094C0AF
{
public:
	cClass5A354595_0094C0AF();   // 0x0094C0AF
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void *GetItems_0094C0AF();
	virtual bool Add(cIGZUnknown *child);
	virtual cIGZUnknown *FindById_0094C0AF(uint32_t id);
	virtual cIGZUnknown *At(uint32_t index);
	virtual uint32_t ValueById_0094C0AF(uint32_t id);
	virtual uint32_t ValueAt_0094C0AF(uint32_t index);
	virtual void ForEach_0094C0AF(uint32_t arg);
	virtual uint32_t Count_0094C0AF();
	virtual bool Broadcast_0094C0AF(uint32_t iid, uint32_t arg);
	virtual ~cClass5A354595_0094C0AF();
	virtual bool HandleAll_0094C0AF(uint32_t arg);
	virtual bool HitTest(const cPoint_0094C0AF *p, uint32_t arg);
};

#pragma code_seg(".text$0094C0AF")
cClass5A354595_0094C0AF::cClass5A354595_0094C0AF()
{
}





#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
