// flags: o1
// Logger service, log interface (+0x1C, vtable 0xAD20D0) slot 9 (inferred
// SetOutputLevel): sets the level of one backend, of a group, or of everything, then
// forwards the call to every backend.
#include <string>
#include "cRZString.h"
#include "cAdTree.h"
#include "cF99LockI.h"

typedef unsigned int uint32_t;
typedef int int32_t;

struct cAdPair { cRZString key; int32_t value; cAdPair(const cRZString &k, uint32_t pos) : key(k, pos, (uint32_t)-1) {} };

struct cF99LockObj { const void *vp; void *data; operator cF99LockI &() { return *(cF99LockI *)this; } };
struct cF99Guard
{
	const void *vtable;
	cF99LockI *cs;
	cF99Guard(cF99LockI &c);   // 0x0048C9F0
	~cF99Guard() { cs->Unlock(); }
};

struct cF99Be
{
	virtual bool QueryInterface(uint32_t iid, void **out) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void s3() = 0;
	virtual bool Slot4(const char *group, int32_t level) = 0;
};
struct cF99BeRef
{
	cF99BeRef() : p(0) {}
	~cF99BeRef() { if (p) p->Release(); }
	cF99Be *p;
};

struct cF99LogIfY {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
	virtual bool FindBackend(const char *name, cF99Be **out) = 0;   // slot 8
	void SetOutputLevel(const char *backend, const char *group, int32_t level);   // 0x00935042 (slot 9)

	unsigned char unknown_0x04[8];
	unsigned *backends;        // +0x0C: list header
	cAdTree tree;              // +0x10
	int32_t defLevel;          // +0x1C
	unsigned char pad_0x20[0x2C - 0x20];
	cF99LockObj lock;          // +0x2C
};

#pragma code_seg(".text$00935042")
void cF99LogIfY::SetOutputLevel(const char *backend, const char *group, int32_t level)
{
	if (backend)
	{
		cF99BeRef be;
		if (FindBackend(backend, &be.p))
			be.p->Slot4(group, level);
		return;
	}
	if (group)
	{
		cRZString s(group);
		void *node = tree.Find(s);
		if (node != tree.header)
			*(int32_t *)((char *)node + 0x24) = level;
		else
		{
			cAdPair p(s, 0);
			p.value = level;
			tree.Insert(p);
		}
	}
	else
	{
		tree.Clear();
		defLevel = level;
	}
	{
	cF99Guard g(lock);
	for (unsigned *it = (unsigned *)*backends; it != backends; it = (unsigned *)*it)
		((cF99Be *)it[2])->Slot4(group, level);
	}
}
#pragma code_seg()
