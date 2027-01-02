#include "cISCPropertyHolder.h"
#include "cISC4Occupant.h"
#include "cISC4BuildingOccupant.h"
#include "cISC4Lot.h"
#include "cISC4Simulator.h"
#include "cISC4OrdinanceSimulator.h"
#include "cISC4AuraSimulator.h"
#include "SC4MessageIDs.h"
typedef unsigned int uint32_t;

class cSC4LotSafeIterator_0068FA60
{
public:
	bool GetNext(cISC4Lot **lot);   // 0x0045D3F0
	void Release();                 // 0x0045D5B0
};
class cISC4LotManager_0068FA60
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual cSC4LotSafeIterator_0068FA60 *GetLotIterator();   // +0x3c
};
class cIGZMessage2Standard_0068FA60
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual uint32_t GetType();   // +0x10
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
	virtual uint32_t GetData1();   // +0x24
	virtual void *GetVoid1();   // +0x28
	virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
	virtual uint32_t GetData2();   // +0x38
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
	virtual uint32_t GetData3();   // +0x4c
};
extern cISC4LotManager_0068FA60 *gLotManager_0068FA60;             // 0x00B43D08
extern cISC4Simulator *gSimulator_0068FA60;               // 0x00B43D5C
extern cISC4OrdinanceSimulator *gOrdinanceSim_0068FA60;   // 0x00B43D90

class cIGZMessageTarget2_0068FA60
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
	virtual bool DoMessage(cIGZMessage2Standard_0068FA60 *message);   // +0x0c
};
class cSC4AuraSimulator_0068FA60 : public cISC4AuraSimulator, public cIGZMessageTarget2_0068FA60
{
public:
	virtual bool DoMessage(cIGZMessage2Standard_0068FA60 *message);

private:
	void UpdateOccupantAura(cISC4Occupant *occupant, bool added);   // 0x0068ECF0
	void DoIdle(uint32_t microseconds);                            // 0x0068F190
	void ReadSimulatorTunableValues();                             // 0x0068D770

	char pad_0x08[0x68];
	int mState;              // +0x70, step of the calculation DoIdle works on, 0: none
	uint32_t mStartDate;     // +0x74
	char pad_0x78[0x10];
	int mGlobalEffect;       // +0x88
	char pad_0x8c[0x48];
	bool field_0xd4;         // +0xd4, the constructor sets it to false
};

#pragma code_seg(".text$0068FA60")
// Handles the messages the aura simulator listens to.
bool cSC4AuraSimulator_0068FA60::DoMessage(cIGZMessage2Standard_0068FA60 *message)
{
	const uint32_t type = message->GetType();
	switch (type)
	{
	case 0x66956810: // agent type 0, which Init (0x0068E6B0) registers for; nothing to do
		// codegen-only: returns here instead of breaking; known only from the bytes
		return true;
	case kSC4MessagePostCityInit:
		// takes the auras of the buildings with a department aura (property 0x2781284f) out and puts them in again
		if (field_0xd4)
		{
			cSC4LotSafeIterator_0068FA60 *lots = gLotManager_0068FA60->GetLotIterator();
			if (lots)
			{
				cISC4Lot *lot;
				while (lots->GetNext(&lot))
				{
					cISC4BuildingOccupant *building = lot->GetBuilding();
					if (building && building->AsOccupant()->AsPropertyHolder()->HasProperty(0x2781284f))
					{
						UpdateOccupantAura(building->AsOccupant(), false);
						UpdateOccupantAura(building->AsOccupant(), true);
					}
				}
				lots->Release();
			}
		}
		break;
	case kSC4MessageSimNewDay: // a new day
	{
		DoIdle(5);
		// false when the calculation is behind: fewer steps done than days passed
		uint32_t state = mState;
		if (state != 0 && state < gSimulator_0068FA60->GetSimDateNumber() - mStartDate)
			return false;
		break;
	}
	case kSC4MessageSimNewMonth: // a new month
		if (mState == 0)
			mState = 1;
		break;
	case kSC4MessageSimIdle: // idle time
		DoIdle(message->GetData3());
		break;
	case kSC4MessageInsertOccupant:
	case kSC4MessageRemoveOccupant:
	{
		cISC4Occupant *occupant = static_cast<cISC4Occupant *>(message->GetVoid1());
		// The reference has no use of its own: with a plain bool cl swaps the registers of message and type. Found by trial; what the
		// original had is unknown.
		const bool &ignored = occupant->AsPropertyHolder()->HasProperty(0x29244db);
		if (!ignored)
			UpdateOccupantAura(occupant, type == kSC4MessageInsertOccupant);
		break;
	}
	case kSC4MessageOrdinanceUpdated:
		mGlobalEffect = gOrdinanceSim_0068FA60->GetCumulativeOffset(0xaa5b8407, 0);
		break;
	case 0xc53d10aa:
	{
		uint32_t group = message->GetData1();
		uint32_t instance = message->GetData2();
		if (group == 0xe7e2c2db && instance == 0xaa023079)
			ReadSimulatorTunableValues();
		break;
	}
	}
	return true;
}
#pragma code_seg()
