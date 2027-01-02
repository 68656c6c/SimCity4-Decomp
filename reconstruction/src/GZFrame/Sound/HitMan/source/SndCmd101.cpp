// flags: o1
// A property value parser (name inferred; 0x54 bytes): the primary interface
// (vtable 0x00AD442C, reference count at +8) and a text-event interface at
// +4 (vtable 0x00AD43FC, derived from a base with vtable 0x00AD21EC; the
// element depth counter at +0xC), three browser strings at +0x14, +0x28,
// +0x3C and an output pointer at +0x50. Constructor, destructor, scalar
// deleting destructor (Load, 0x00941679, is in f101_cmd_nm.cpp).
#include "gzcom.h"
#include "cRZAutoRefCount.h"

struct cBStrF101
{
	uint32_t d[5];
	cBStrF101();    // 0x00578390
	~cBStrF101();   // 0x00414250
};

class __declspec(novtable) cIF101A
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual bool Load(cIGZUnknown *stream, uint32_t arg) = 0;
	virtual void S4() = 0;
	virtual ~cIF101A() {}
};

class cIF101B
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void B3() = 0;
	virtual void B4() = 0;
	virtual void B5() = 0;
	virtual void B6() = 0;
	virtual void B7() = 0;
};
struct cRC101 { int refs; int spare; cRC101() : refs(0), spare(0) {} };

class cCmdF101 : public cIF101A, public cIF101B, public cRC101
{
public:
	cCmdF101();
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Load(cIGZUnknown *stream, uint32_t arg);
	virtual void S4();
	virtual ~cCmdF101();
	virtual void B3();
	virtual void B4();
	virtual void B5();
	virtual void B6();
	virtual void B7();
	bool flag;
	cBStrF101 s1, s2, s3;
	void *out;
};

#pragma code_seg(".text$009406CB")
cCmdF101::cCmdF101() : flag(false), out(0)
{
}
#pragma code_seg(".text$009407CB")
cCmdF101::~cCmdF101()
{
}
#pragma code_seg()
