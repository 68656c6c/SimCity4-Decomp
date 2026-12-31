// flags: o1
// cABA06EF4Impl_00943809::Slot3 (0x00943809, class model in f165_aba5.cpp): handles a start-element with its
// attribute list; copies the attributes into the entries map. Names inferred.
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cIFaceB.h"
#include "cIPrimA.h"
#include "cIniEntries48.h"
#include "cPtr48.h"
#include "cRC48.h"
#include "cStrBuf48.h"

struct cSTmp_00943809   // a string temporary whose destructor is the implicit one (no vptr store)
{
	cSTmp_00943809();   // 0x00578390
	virtual void V0_00943809();
	std::string s;
	uint32_t rc;
};

class cABA06EF4Impl_00943809 : public cIPrimA, public cIFaceB, public cRC48
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Slot3(uint32_t a, const char **attrs, uint32_t n, uint32_t d);
	virtual bool Slot3(uint32_t, uint32_t);
protected:
	cPtr48 owner;
	cIniEntries48 entries;
	cStrBuf48 name;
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
