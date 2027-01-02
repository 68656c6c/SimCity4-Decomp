// flags: o1
// cABA06EF4Impl::Slot5 (0x00940868): appends a string to the name at +0x1C.
#include "gzcom.h"
#include <string.h>
#include <string>
#include "cRZString.h"
#include "cIFaceB.h"
#include "cIPrimA.h"
#include "cIniEntries48.h"
#include "cPtr48.h"
#include "cRC48.h"
#include "cStrBuf48.h"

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

#pragma code_seg(".text$00940868")
bool cABA06EF4Impl::Slot5(const char *s, uint32_t unused)
{
	cRZString tmp(s);
	((cIGZString &)name).Append(tmp);
	return true;
}
#pragma code_seg()
