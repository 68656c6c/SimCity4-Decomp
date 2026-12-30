// flags: o1
// cABA06EF4Impl_00943809::Slot3 (0x00943809, class model in f165_aba5.cpp): handles a start-element with its
// attribute list; copies the attributes into the entries map. Names inferred.
#include <string>
#include "gzcom.h"
#include "cRZString.h"

struct cSTmp_00943809   // a string temporary whose destructor is the implicit one (no vptr store)
{
	cSTmp_00943809();   // 0x00578390
	virtual void V0_00943809();
	std::string s;
	uint32_t rc;
};

struct cIniEntries48_00943809
{
	cIniEntries48_00943809();
	~cIniEntries48_00943809();
	cRZString &Index(const cRZString &key);   // 0x0081D700
	char d[0xC];
};
struct cStrBuf48_00943809 : public cRZString { };

class cIFaceB_00943809
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void Slot3() = 0;
};

class __declspec(novtable) cIPrimA_00943809
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual bool Slot3(uint32_t a, const char **attrs, uint32_t n, uint32_t d) = 0;
};

struct cRC48_00943809 { int32_t refCount; cRC48_00943809() : refCount(0) {} };
struct cPtr48_00943809 { cIGZUnknown *p; cPtr48_00943809() : p(0) {} ~cPtr48_00943809() { if (p) p->Release(); } };

class cABA06EF4Impl_00943809 : public cIPrimA_00943809, public cIFaceB_00943809, public cRC48_00943809
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Slot3(uint32_t a, const char **attrs, uint32_t n, uint32_t d);
protected:
	cPtr48_00943809 owner;
	cIniEntries48_00943809 entries;
	cStrBuf48_00943809 name;
};

extern const char gAttrA_00943809[];   // 0x00A8FA18
extern const char gAttrB_00943809[];   // 0x00AAD920

#pragma code_seg(".text$00943809")
bool cABA06EF4Impl_00943809::Slot3(uint32_t a, const char **attrs, uint32_t n, uint32_t d)
{
	name.clear();
	cSTmp_00943809 first;
	cSTmp_00943809 second;
	uint32_t i = n;
	const char **p = attrs;
	while (i)
	{
		cRZString key(*p++);
		cRZString val(*p++);
		if (strcmp(key.ToChar(), gAttrA_00943809) == 0)
			*(cRZString *)&first = val;
		else if (strcmp(key.ToChar(), gAttrB_00943809) == 0)
			*(cRZString *)&second = val;
		entries.Index(key) = val;
		i -= 2;
	}
	return true;
}
#pragma code_seg()
// submitted: e7-a; model claude-fable-5-2
