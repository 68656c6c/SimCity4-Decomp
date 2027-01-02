// flags: o1
// Logger service pieces (inferred names): the two allocator-singleton getters,
// and methods of the log interface at +0x1C (vtable 0xAD20D0): RemoveAllOutputBackEnds
// (slot 5), CreateBackend (slot 7), DumpOutputLevels (slot 14).
#include <string.h>
#include <string>
#include "cRZString.h"
#include "cF99LockI.h"

struct cF99AllocI
{
	virtual void a0() = 0;
	virtual void a1() = 0;
	virtual void a2() = 0;
	virtual void a3() = 0;
	virtual void Free(void *p) = 0;
};

struct cF99SvcRef
{
	cF99AllocI *p;
	cF99SvcRef();     // 0x00411840
	~cF99SvcRef();    // 0x00411870
};

extern cF99AllocI *g_f99AllocA;   // 0x00B63308
extern cF99AllocI *g_f99AllocB;   // 0x00B6330C

#pragma code_seg(".text$00933CE3")
cF99AllocI *F99AllocA()
{
	if (g_f99AllocA == 0)
	{
		cF99SvcRef r;
		g_f99AllocA = r.p;
	}
	return g_f99AllocA;
}

#pragma code_seg(".text$00933D0F")
cF99AllocI *F99AllocB()
{
	if (g_f99AllocB == 0)
	{
		cF99SvcRef r;
		g_f99AllocB = r.p;
	}
	return g_f99AllocB;
}

struct cF99LockObj { const void *vp; void *data; operator cF99LockI &() { return *(cF99LockI *)this; } };
struct cF99Guard
{
	const void *vtable;
	cF99LockI *cs;
	cF99Guard(cF99LockI &c);   // 0x0048C9F0
	~cF99Guard() { cs->Unlock(); }
};

struct cF99ListB { unsigned *hdr; void Clear(); };   // 0x009677E6

// output sink: Write(const char*) at slot 0xE, Write(cRZString&) at 0xF
struct cF99Out {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0;
    virtual void WriteC(const char *s) = 0; virtual void WriteS(const cRZString &s) = 0; };
// a backend (cAdBase-like): Release slot 2, Dump(stream) slot 6, name slot 9
struct cF99Be { virtual bool QueryInterface(uint32_t iid, void **out) = 0; virtual uint32_t AddRef() = 0; virtual uint32_t Release() = 0;
	virtual void s3() = 0; virtual void s4() = 0; virtual void s5() = 0;
	virtual void Dump(cF99Out *out) = 0; virtual void s7() = 0; virtual void s8() = 0; virtual const char *GetName() = 0; };

void *__cdecl F99RbInc(void *node);                                     // 0x0040D4C0
struct cF99LogIfX;
void __cdecl LevelDescriptionFromLogLevel(cF99LogIfX *log, int value, cRZString *out);   // 0x00933BA6

struct cF99LogIfX
{
	virtual void v0();
	void RemoveAllOutputBackEnds();   // 0x00933E24 (vtable slot 5)
	void Add(const char *name, cF99Be *be);   // slot 3 (0x00934D4B), bound by address
	void DumpOutputLevels(cF99Out *out);   // 0x00933FAA

	unsigned char unknown_0x04[8];
	cF99ListB backends;        // +0x0C
	void *treeHeader;          // +0x10
	unsigned char treeRest[8];
	int defLevel;              // +0x1C
	unsigned char pad_0x20[0x2C - 0x20];
	cF99LockObj lock;          // +0x2C
};

#pragma code_seg(".text$00933E24")
void cF99LogIfX::RemoveAllOutputBackEnds()
{
	cF99Guard g(lock);
	backends.Clear();
}


#pragma code_seg(".text$00933FAA")
void cF99LogIfX::DumpOutputLevels(cF99Out *out)
{
	out->WriteC("All Backends:\n");
	out->WriteC("-------------\n");
	cRZString tmp;
	cF99LogIfX *self = ((char *)this - 0x1C) ? this : 0;
	LevelDescriptionFromLogLevel(self, defLevel, &tmp);
	out->WriteC("All unspecified groups showing ");
	out->WriteS(tmp);
	out->WriteC("\n");
	for (void *n = *(void **)((char *)treeHeader + 8); n != treeHeader; n = F99RbInc(n))
	{
		LevelDescriptionFromLogLevel(self, *(int *)((char *)n + 0x24), &tmp);
		out->WriteC("Group '");
		out->WriteS(*(cRZString *)((char *)n + 0x10));
		out->WriteC("' showing ");
		out->WriteS(tmp);
		out->WriteC("\n");
	}
	out->WriteC("-------------\n");
	cF99Guard g(lock);
	for (unsigned *it = (unsigned *)*backends.hdr; it != backends.hdr; it = (unsigned *)*it)
		((cF99Be *)it[2])->Dump(out);
}

#pragma code_seg()
