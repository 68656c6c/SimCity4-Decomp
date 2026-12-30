// flags: o1
// cABA06EF4Impl::Slot5 (0x00940868): appends a string to the name at +0x1C.
#include "gzcom.h"
#include <string.h>
#include <string>
#include "cRZString.h"
struct cIniEntries48 { cIniEntries48(); ~cIniEntries48(); char d[0xC]; };   // 0x0081D200 / 0x0081D1B0
struct cStrBuf48 : public cRZString { };

class cIFaceB
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void Slot3() = 0;
};

class __declspec(novtable) cIPrimA
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void Slot3() = 0;
	virtual void Slot4() = 0;
	virtual bool Slot5(const char *s, uint32_t unused) = 0;
	virtual void Slot6() = 0;
	virtual void Slot7() = 0;
	virtual void Slot8() = 0;
	virtual void Slot9() = 0;
	virtual void Slot10() = 0;
	virtual bool Slot11(uint32_t, uint32_t, uint32_t, uint32_t) = 0;
};

struct cRC48 { int32_t refCount; cRC48() : refCount(0) {} };
struct cPtr48 { cIGZUnknown *p; cPtr48() : p(0) {} ~cPtr48() { if (p) p->Release(); } };

class cABA06EF4Impl : public cIPrimA, public cIFaceB, public cRC48
{
public:
	cABA06EF4Impl();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void Slot3();
	virtual void Slot4();
	virtual bool Slot5(const char *s, uint32_t unused);
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual bool Slot11(uint32_t, uint32_t, uint32_t, uint32_t);
	virtual ~cABA06EF4Impl();
protected:
	cPtr48 owner;
	cIniEntries48 entries;
	cStrBuf48 name;
};

#pragma code_seg(".text$00940868")
bool cABA06EF4Impl::Slot5(const char *s, uint32_t unused)
{
	cRZString tmp(s);
	((cIGZString &)name).Append(tmp);
	return true;
}
#pragma code_seg()
