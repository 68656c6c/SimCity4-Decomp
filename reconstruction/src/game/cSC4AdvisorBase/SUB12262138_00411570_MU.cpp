#include <string>
#include <set>
#include "cISC4Advice.h"
#include "cISC4BuildingOccupant.h"
#include "cRZString.h"
#include "cSC4Advisor.h"

class cRZMessage2Standard_00411570 : public cIGZUnknown
{
public:
	cRZMessage2Standard_00411570();                    // 0x009134D6
	static void *operator new(unsigned int size);   // 0x009133DA
	char pad[0x2c - 4];
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType() const;
	virtual void SetType_00411570(uint32_t type);                 // +0x14
	virtual bool OpEq_00411570(const cRZMessage2Standard_00411570 &other) const;
	virtual bool OpLess_00411570(const cRZMessage2Standard_00411570 &other) const;
	virtual bool GetHasData1_00411570() const;
	virtual uint32_t GetData1() const;
	virtual void *GetVoid1() const;
	virtual void SetData1_00411570(uint32_t data);                // +0x2C
	virtual void SetVoid1_00411570(void *data);
	virtual bool GetHasData2_00411570() const;
	virtual uint32_t GetData2() const;
	virtual void *GetVoid2_00411570() const;
	virtual void SetData2_00411570(uint32_t data);                // +0x40
	virtual void SetVoid2_00411570(void *data);
	virtual bool GetHasData3_00411570() const;
	virtual uint32_t GetData3_00411570() const;
	virtual void *GetVoid3_00411570() const;
	virtual void SetData3_00411570(uint32_t data);
	virtual void SetVoid3_00411570(void *data);
	virtual bool GetHasData4_00411570() const;
	virtual uint32_t GetData4_00411570() const;
	virtual void *GetVoid4_00411570() const;
	virtual void SetData4_00411570(uint32_t data);
	virtual void SetVoid4_00411570(void *data);
	virtual bool GetHasString_00411570() const;
	virtual bool GetString_00411570(uint32_t iid, void **outPtr);
	virtual void SetString_00411570(cIGZString *str);
	virtual bool GetHasIGZUnknown_00411570() const;
	virtual cIGZUnknown *GetIGZUnknown_00411570();
	virtual void SetIGZUnknown_00411570(cIGZUnknown *unknown);    // +0x84
};

// ---- the interfaces used here (slots not used are placeholders)
class cISCPropertyHolder_00411570;
class cISC4Occupant_00411570 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00411570() = 0; virtual void vfn_0x10_00411570() = 0; virtual void vfn_0x14_00411570() = 0;
	virtual cISCPropertyHolder_00411570 *AsPropertyHolder() = 0;   // +0x18
	virtual uint32_t GetType() = 0;                       // +0x1C
};
struct cBuildingAdviceInfo_00411570
{
	cBuildingAdviceInfo_00411570() : field_0x00_00411570(0), field_0x04_00411570(0), messageID(0) {}

	uint32_t field_0x00_00411570;
	uint32_t field_0x04_00411570;
	uint32_t messageID;                                   // +0x08, passed on to post_self_update
};
class cISC4BuildingAdviceTable_00411570 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00411570() = 0; virtual void vfn_0x10_00411570() = 0; virtual void vfn_0x14_00411570() = 0; virtual void vfn_0x18_00411570() = 0;
	virtual void vfn_0x1c_00411570() = 0; virtual void vfn_0x20_00411570() = 0; virtual void vfn_0x24_00411570() = 0; virtual void vfn_0x28_00411570() = 0;
	virtual void vfn_0x2c_00411570() = 0; virtual void vfn_0x30_00411570() = 0; virtual void vfn_0x34_00411570() = 0;
	virtual bool GetInfo(uint32_t buildingType, cBuildingAdviceInfo_00411570 &info) = 0;   // +0x38
};
extern cISC4BuildingAdviceTable_00411570 *gSvcB43D68_00411570;   // 0x00B43D68
class cISC4AdviceStatusTable_00411570 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00411570() = 0; virtual void vfn_0x10_00411570() = 0; virtual void vfn_0x14_00411570() = 0;
	virtual const uint8_t *GetStatus(uint32_t guid) = 0;  // +0x18
};
extern cISC4AdviceStatusTable_00411570 *gCivicSim_00411570;      // 0x00B43DB4

bool GetPropertyValue_00411570(cISCPropertyHolder_00411570 *holder, uint32_t property, bool &value);   // 0x005FD390
// the binary asks for the holder first and only then clears the result and takes its address (0x004115EF..0x004115FD);
// written in place in DoMessage the order is the other way round (tested)
// codegen-only: forceinline, plain inline form tested (cl calls it, the original expands it)
__forceinline bool GetBoolProperty_00411570(cISCPropertyHolder_00411570 *holder, uint32_t property)
{
	bool value = false;
	GetPropertyValue_00411570(holder, property, value);
	return value;
}
// reference-counted pointer whose AsPPVoid is the shared out-of-line function at 0x004F20A0
template <class T> class cQueryRef_00411570
{
public:
	cQueryRef_00411570() : p(0) {}
	~cQueryRef_00411570()
	{
		if (p)
			p->Release();
	}
	void **AsPPVoid();                       // 0x004F20A0
	T *operator->() const { return p; }
	T *p;
};

#pragma code_seg(".text$00411570")
bool cSC4AdvisorBase::DoMessage(cIGZMessage2 *message)
{
	cRZMessage2Standard_00411570 *standardMessage = (cRZMessage2Standard_00411570 *)message;
	switch ((int32_t)standardMessage->GetType())
	{
	case 0xC2C09554:
		post_self_update(2, 0);
		break;
	case 0x99EF1142:
	case 0x99EF1143:
	{
		cISC4Occupant_00411570 *occupant = (cISC4Occupant_00411570 *)standardMessage->GetVoid1();
		if (occupant->GetType() == 0x278128A0 && GetBoolProperty_00411570(occupant->AsPropertyHolder(), 0xEA3209F8))
		{
			cQueryRef_00411570<cISC4BuildingOccupant> building;
			cBuildingAdviceInfo_00411570 info;
			if (occupant->QueryInterface(0x87DDA3A9, building.AsPPVoid()))
			{
				cISC4BuildingAdviceTable_00411570 *table = gSvcB43D68_00411570;
				if (table && table->GetInfo(building->GetBuildingType(), info))
					post_self_update(1, info.messageID);
			}
		}
		break;
	}
	case 0xCA8F3DB6:
		if (standardMessage->GetData1() == 1)
		{
			uint32_t guid = standardMessage->GetData2();
			cISC4Advice *advice = GetAdviceByGUID(guid);
			if (advice)
			{
				advice->GetTrigger();
				const uint8_t *status = gCivicSim_00411570->GetStatus(guid);
				if (!status || !(*status & 2))
				{
					advice->SetFlags(8, true);
					mUpdateVariables = true;
				}
			}
		}
		else if (standardMessage->GetData1() == 2)
		{
			std::vector<cAdviceInfo>::iterator it = mAdvices.begin(), last = mAdvices.end();
			while (it != last)
			{
				cISC4Advice *advice = (it++)->advice;
				if (advice && advice->CheckFlags(0x1000))
					advice->GetTrigger();
			}
		}
		break;
	case 0x26D31EC1:
		update_variables();
		break;
	case 0xEA8AE29A:
		for (int i = 0, count = (int)mAdvices.size(); i < count; ++i)
		{
			cAdviceInfo &entry = mAdvices[i];
			cRZAutoRefCount<cIGZSerializable> serializable;
			if (entry.advice->QueryInterface(0xE4FDA3D4, (void **)&serializable.p) &&
			    serializable->GetGZCLSID() == 0xAA371C32)
				entry.advice->GetTrigger();
		}
		break;
	}
	return cSC4Advisor::DoMessage(message);
}
#pragma code_seg()
