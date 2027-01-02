#include "cGZDate.h"
#include "cGZPersistResourceKey.h"
#include "cIGZMessageTarget2.h"
#include "cISC4PropOccupant.h"
#include "cISC4PropOccupantTerrainDecal.h"
#include "cISTEOverlayManager.h"
#include "cRZAutoRefCount.h"
#include "cSC4Occupant.h"

struct cPropTiming { int32_t field_0x00, field_0x04; cGZDate field_0x08, field_0x18; static void operator delete(void *block); };   // our name; delete: 0x005E5620, ~cGZDate(): 0x009128BF

template <class T> struct cOwnedPtr   // our name
{
	void Reset()
	{
		if (p)
		{
			delete p;
			p = 0;
		}
	}
	T *p;
};

class cISC4AnimationTimerManager   // our name
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void RemoveTarget(cIGZMessageTarget2 *target, uint32_t interval);   // +0x18, our name
};
namespace SL { cISC4AnimationTimerManager *ATM(); }   // 0x00602600

// The fields behind cSC4Occupant are of cSC4PropOccupant up to +0x6c. Names of the fields are ours.
class cSC4PropOccupantTerrainDecal_E4B0_005EE4B0 : public cISC4PropOccupantTerrainDecal, public cISC4PropOccupant, public cIGZMessageTarget2, public cSC4Occupant
{
public:
	virtual uint32_t Release();
	virtual bool Shutdown();

	char pad_0x40[0x58 - 0x40];
	cOwnedPtr<cPropTiming> timing;                         // +0x58
	char pad_0x5c[0x6c - 0x5c];
	uint32_t decalId;                                      // +0x6c
	cGZPersistResourceKey textureKey;                      // +0x70
	char pad_0x7c[0x99 - 0x7c];
	bool field_0x99;                                       // the object holds a reference to itself
	bool field_0x9a;                                       // it gets messages of the timer
	cRZAutoRefCount<cISTEOverlayManager> overlayManager;   // +0x9c
};
#pragma code_seg(".text$005EE4B0")
bool cSC4PropOccupantTerrainDecal_E4B0_005EE4B0::Shutdown()
{
	if (IsInitialized())
	{
		if (overlayManager)
		{
			overlayManager->RemoveOverlay(decalId);
			decalId = -1;
			overlayManager.AsPPVoid();   // only releases the pointer
		}
		textureKey.instance = 0;
		timing.Reset();
		cSC4Occupant::Shutdown();
		if (field_0x9a)
		{
			cISC4AnimationTimerManager *timers = SL::ATM();
			if (timers)
				timers->RemoveTarget(this, 0xc0);
			field_0x9a = false;
		}
		if (field_0x99)
		{
			Release();
			field_0x99 = false;
		}
	}
	return true;
}
#pragma code_seg()
