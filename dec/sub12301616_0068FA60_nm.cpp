typedef unsigned int uint32_t;

class cISCPropertyHolder_0068FA60
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
	virtual bool HasProperty(uint32_t property);   // +0x0c
};
class cISC4Occupant_0068FA60
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual cISCPropertyHolder_0068FA60 *AsPropertyHolder();   // +0x18
};
class cISC4BuildingOccupant_0068FA60
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
	virtual cISC4Occupant_0068FA60 *AsOccupant();   // +0x0c
};
class cISC4Lot_0068FA60
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
	virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
	virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
	virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9c();
	virtual void vfn_0xa0(); virtual void vfn_0xa4(); virtual void vfn_0xa8(); virtual void vfn_0xac();
	virtual void vfn_0xb0(); virtual void vfn_0xb4(); virtual void vfn_0xb8(); virtual void vfn_0xbc();
	virtual cISC4BuildingOccupant_0068FA60 *GetBuilding();   // +0xc0
};
class cSC4LotSafeIterator_0068FA60
{
public:
	bool GetNext(cISC4Lot_0068FA60 **lot);   // 0x0045D3F0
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
class cISC4Simulator_0068FA60
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual uint32_t GetSimDateNumber();   // +0x20
};
class cISC4OrdinanceSimulator_0068FA60
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual int GetCumulativeOffset(uint32_t property, uint32_t);   // +0x60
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
extern cISC4Simulator_0068FA60 *gSimulator_0068FA60;               // 0x00B43D5C
extern cISC4OrdinanceSimulator_0068FA60 *gOrdinanceSim_0068FA60;   // 0x00B43D90

class cISC4AuraSimulator_0068FA60
{
public:
	virtual void vfn_0x00();
};
class cIGZMessageTarget2_0068FA60
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
	virtual bool DoMessage(cIGZMessage2Standard_0068FA60 *message);   // +0x0c
};
class cSC4AuraSimulator_0068FA60 : public cISC4AuraSimulator_0068FA60, public cIGZMessageTarget2_0068FA60
{
public:
	virtual bool DoMessage(cIGZMessage2Standard_0068FA60 *message);

private:
	void UpdateOccupantAura(cISC4Occupant_0068FA60 *occupant, bool added);   // 0x0068ECF0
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
	case 0x26d31ec1:
		// takes the auras of the buildings with a department aura (property 0x2781284f) out and puts them in again
		if (field_0xd4)
		{
			cSC4LotSafeIterator_0068FA60 *lots = gLotManager_0068FA60->GetLotIterator();
			if (lots)
			{
				cISC4Lot_0068FA60 *lot;
				while (lots->GetNext(&lot))
				{
					cISC4BuildingOccupant_0068FA60 *building = lot->GetBuilding();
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
	case 0x66956814: // a new day
	{
		DoIdle(5);
		// false when the calculation is behind: fewer steps done than days passed
		uint32_t state = mState;
		if (state != 0 && state < gSimulator_0068FA60->GetSimDateNumber() - mStartDate)
			return false;
		break;
	}
	case 0x66956816: // a new month
		if (mState == 0)
			mState = 1;
		break;
	case 0x6695681a: // idle time
		DoIdle(message->GetData3());
		break;
	case 0x99ef1142:
	case 0x99ef1143:
	{
		cISC4Occupant_0068FA60 *occupant = static_cast<cISC4Occupant_0068FA60 *>(message->GetVoid1());
		const bool ignored = occupant->AsPropertyHolder()->HasProperty(0x29244db);
		if (!ignored)
			UpdateOccupantAura(occupant, type == 0x99ef1142);
		break;
	}
	case 0xc2c09554:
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

// submitted: alfrothull; model claude-opus-5-6
