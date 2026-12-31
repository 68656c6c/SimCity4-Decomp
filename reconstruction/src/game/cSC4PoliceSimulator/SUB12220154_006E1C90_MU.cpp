// cSC4PoliceSimulator_006E1C90::EndJailbreak (006E1C90)
#include <stddef.h>
#include <new>
#include <list>
#include <algorithm>
#include <string>
#include "cRZString.h"
#include "cIGZMessageServer.h"
#include "cISC4App.h"
#include "cISC4Occupant.h"
#include "cGZAllocatorServiceSTLAllocator.h"

// List allocator on the game's allocator service (as in submissions/match/0048D800.cpp).
struct cIGZAllocatorService_006E1C90 {
	virtual void vfn_0x00_006E1C90(); virtual void vfn_0x04_006E1C90(); virtual void vfn_0x08_006E1C90();
	virtual void *Allocate(uint32_t n);
	virtual void Deallocate(void *p);
};
extern cIGZAllocatorService_006E1C90 *gListAllocService_006E1C90;   // 0xB207E4


// Virtual slots without a known role are named after their vtable offset.
#define SLOT_006E1C90(n) virtual void vfn_0x##n();
#define SLOT4_006E1C90(n) SLOT_006E1C90(n##0) SLOT_006E1C90(n##4) SLOT_006E1C90(n##8) SLOT_006E1C90(n##c)

class cGZMessage
{
public:
	cGZMessage();                                    // 0x009134D6
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void SetType(uint32_t type);             // +0x14
	virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void SetData1(void *data);               // +0x30
	virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
	virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
	virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
	virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
	virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80();
	virtual void SetData2(void *data);               // +0x84
	static void *operator new(size_t size);          // 0x009133DA

	char pad_0x04[0x28];                             // TODO(layout): only the size (0x2c) is known
};
class cISCLua
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void EndSituation(const cRZString &name, cISC4Occupant *occupant);   // +0x30
};
extern cISC4App *gSC4App_006E1C90;                            // 0x00B43CEC
extern const char *kJailbreakSituation_006E1C90;              // 0x00B0D3F4, "jailbreak"

typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > tOccupantList_006E1C90;
class cSC4PoliceSimulator_006E1C90   // TODO(layout)
{
public:
	SLOT4_006E1C90(0) SLOT4_006E1C90(1) SLOT4_006E1C90(2) SLOT4_006E1C90(3) SLOT4_006E1C90(4) SLOT4_006E1C90(5) SLOT4_006E1C90(6) SLOT4_006E1C90(7) SLOT_006E1C90(80)
	virtual bool IsJail_006E1C90(cISC4Occupant *occupant);    // +0x84
	SLOT_006E1C90(88) SLOT_006E1C90(8c) SLOT4_006E1C90(9) SLOT_006E1C90(a0)
	virtual bool EndJailbreak(cISC4Occupant *jail);  // +0xa4

	char pad_0x04[0x6c];
	cIGZMessageServer *messageServer;                // +0x70
	char pad_0x74[0xf0];
	tOccupantList_006E1C90 jailbreaks;                        // +0x164
};
#pragma code_seg(".text$006E1C90")
bool cSC4PoliceSimulator_006E1C90::EndJailbreak(cISC4Occupant *jail)
{
	if (jail && IsJail_006E1C90(jail))
	{
		cISCLua *situations = gSC4App_006E1C90->GetLuaInterpreter();
		if (situations)
			situations->EndSituation(kJailbreakSituation_006E1C90, jail);
		tOccupantList_006E1C90::iterator it = jailbreaks.begin();
		for (; it != jailbreaks.end(); ++it)
		{
			if (jail == *it)
				break;
		}
		if (it != jailbreaks.end())
		{
			cGZMessage *message = new cGZMessage;
			if (message)
				message->AddRef();
			message->SetType(0x2a614892);
			message->SetData1(this);
			message->SetData2(jail);
			messageServer->MessagePost(*message, 0);
			jailbreaks.erase(it);
			jail->Release();
			message->Release();
		}
	}
	return false;
}
#pragma code_seg()
