// flags: o1
// cClassABA06EF4 (director 0x9B2D3D2F class; constructor 0x00935E15, size 0x30,
// vtable 0x00AD22C4, second interface at +4 vtable 0x00AD22B4). Inferred name
// cABA06EF4Impl: it holds an ini-file entry table (+0x10) and a name (+0x1C).
#include "gzcom.h"
#include "cIFaceB.h"
#include "cIPrimA.h"
#include "cIniEntries48.h"
#include "cPtr48.h"
#include "cRC48.h"

struct cStrBuf48 { cStrBuf48(); ~cStrBuf48(); char d[0x14]; };              // 0x00578390 / 0x00414250

class cABA06EF4Impl : public cIPrimA, public cIFaceB, public cRC48
{
public:
	cABA06EF4Impl();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Slot3(uint32_t a, const char **attrs, uint32_t n, uint32_t d);
	virtual void Slot4();
	virtual bool Slot5(const char *s, uint32_t unused);
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual bool Slot11(uint32_t, uint32_t, uint32_t, uint32_t);
	virtual bool Slot3(uint32_t, uint32_t);
	virtual ~cABA06EF4Impl();
protected:
	cPtr48 owner;
	cIniEntries48 entries;
	cStrBuf48 name;
};

#pragma code_seg(".text$00935E15")
cABA06EF4Impl::cABA06EF4Impl()
{
}

#pragma code_seg(".text$00935E48")
bool cABA06EF4Impl::QueryInterface(uint32_t iid, void **outPtr)
{
	switch (iid)
	{
	case 1:
	case 0xCBA0711A:
		*outPtr = (cIFaceB *)this;
		AddRef();
		return true;
	case 0x4B6B9C9B:
		*outPtr = this;
		AddRef();
		return true;
	}
	return false;
}

#pragma code_seg(".text$00935E89")
uint32_t cABA06EF4Impl::Release()
{
	if (refCount == 1)
	{
		delete this;
		return 0;
	}
	return --refCount;
}

#pragma code_seg(".text$00935EA0")
bool cABA06EF4Impl::Slot11(uint32_t, uint32_t, uint32_t, uint32_t)
{
	return true;
}

#pragma code_seg(".text$00935EFA")
cABA06EF4Impl::~cABA06EF4Impl()
{
}
#pragma code_seg()
