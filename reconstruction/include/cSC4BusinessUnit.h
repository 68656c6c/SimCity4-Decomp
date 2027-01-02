#ifndef SC4_CSC4BUSINESSUNIT_H
#define SC4_CSC4BUSINESSUNIT_H
// cISC4BusinessUnit and cSC4BusinessUnit: lots that are developed together and can send their travellers to the lot of one of them (0x006CB4D0);
// 0x20 bytes. The constructor 0x006C0800 stores the class tables 0x00AB18DC (+0, 6 slots), 0x00AB18C4 (+4) and 0x00AB1860 (+8).
// The names of the classes and functions are those of the Mac builds (SC4000/SC4Sim/source/SC4Lot.cpp), GetGZCLSID() is the name of the slot in
// cIGZSerializable.h; the name of the field is ours.
#include <list>
#include <stddef.h>
#include "cIGZSerializable.h"
#include "cISC4Lot.h"
#include "cRZAutoRefCount.h"
#include "cSCPropertyHolder.h"
#include "gzcom.h"

class cISC4BusinessUnit : public cIGZUnknown   // IID 0x6A233069
{
public:
	virtual void Add(cISC4Lot *pLot) = 0;   // slot 3
	virtual void Remove(cISC4Lot *pLot) = 0;
	virtual std::list<cRZAutoRefCount<cISC4Lot> > *GetMembers() = 0;
};

class cSC4BusinessUnit : public cISC4BusinessUnit, public cIGZSerializable, public cSCPropertyHolder
{
public:
	cSC4BusinessUnit();   // 0x006C0800

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006BF390
	virtual uint32_t AddRef();   // 0x004664A0
	virtual uint32_t Release();   // 0x006BFE40

	virtual void Add(cISC4Lot *pLot);   // 0x006C0940
	virtual void Remove(cISC4Lot *pLot);   // 0x006C08B0
	virtual std::list<cRZAutoRefCount<cISC4Lot> > *GetMembers();   // 0x008085F0

	virtual bool Write(cIGZOStream &stream);   // 0x006C0370
	virtual bool Read(cIGZIStream &stream);   // 0x006C09E0
	virtual uint32_t GetGZCLSID();   // 0x006BF380, 0x4A232DA8

private:
	std::list<cRZAutoRefCount<cISC4Lot> > mMembers;   // +0x1c

	friend struct cSC4BusinessUnitLayout;
};

struct cSC4BusinessUnitLayout   // checks at compile time, no code
{
	typedef char AtMembers[offsetof(cSC4BusinessUnit, mMembers) == 0x1c ? 1 : -1];
	typedef char Size[sizeof(cSC4BusinessUnit) == 0x20 ? 1 : -1];
};

#endif
