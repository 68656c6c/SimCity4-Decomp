// flags: o1
// cClassDC1F73D6 (name inferred; vtable 0x00AD73D4, 7 slots, constructor
// 0x00969E08): keeps a list of numeric keys (parsed from strings) and the
// resource service (+8). Slot 3 (0x00969BF2) is not done here.
#include <string>
#include <list>
#include <algorithm>
#include "gzcom.h"
#include "cRZString.h"

unsigned long RZStringToULong(const char *s);   // 0x0090FE93

struct cResPtr
{
	cResPtr();    // 0x004496C0
	~cResPtr();   // 0x004495C0
	cIGZUnknown *p;
};
struct cResRef
{
	cResRef() : p(0) {}
	~cResRef()
	{
		if (p)
			p->Release();
	}
	cResRef &Assign(cIGZUnknown *q);   // 0x005447B0
	cIGZUnknown *p;
};

class cClassDC1F73D6
{
public:
	cClassDC1F73D6();   // 0x00969E08
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool S3(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);
	virtual bool AddKey(uint32_t unused, const cIGZString &s);
	virtual void RemoveKey(uint32_t key);
	virtual ~cClassDC1F73D6();

	uint32_t refCount;          // +4
	cResRef res;                // +8
	std::list<uint32_t> keys;   // +0xC
};

#pragma code_seg(".text$00969E08")
cClassDC1F73D6::cClassDC1F73D6() : refCount(0)
{
	cResPtr r;
	res.Assign(r.p);
}

#pragma code_seg(".text$00969E68")
cClassDC1F73D6::~cClassDC1F73D6()
{
}

#pragma code_seg(".text$00969DD8")
void cClassDC1F73D6::RemoveKey(uint32_t key)
{
	std::list<uint32_t>::iterator it = keys.begin();
	std::list<uint32_t>::iterator end = keys.end();
	for (; it != end; ++it)
	{
		if (*it == key)
		{
			keys.erase(it);
			break;
		}
	}
}

#pragma code_seg(".text$00969EA3")
bool cClassDC1F73D6::AddKey(uint32_t unused, const cIGZString &s)
{
	RemoveKey(unused);
	cRZString str(s);
	uint32_t k = RZStringToULong(str.ToChar());
	keys.push_back(k);
	return true;
}

#pragma code_seg()
