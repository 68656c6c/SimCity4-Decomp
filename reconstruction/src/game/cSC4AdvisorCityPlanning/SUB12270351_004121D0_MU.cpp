#include <string>
#include <set>
#include "cGZPersistResourceKey.h"
#include "cISC4Advice.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4BuildingOccupant.h"
#include "cRZMessage2Standard.h"
#include "cRZString.h"
#include "cSC4Advisor.h"
#include "SC4MessageIDs.h"

// ---- stand-in service interfaces (only the used slots)
class cISC4SimpleOccupant_004121D0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_004121D0() = 0; virtual void *AsPropertyHolder_004121D0() = 0;
	virtual uint32_t GetType() = 0;                      // +0x1C
	virtual void S08() = 0; virtual void S09_004121D0() = 0; virtual void S10_004121D0() = 0; virtual void S11_004121D0() = 0;
	virtual void S12() = 0; virtual void S13_004121D0() = 0; virtual void S14_004121D0() = 0; virtual void S15_004121D0() = 0;
	virtual void S16() = 0; virtual void S17_004121D0() = 0; virtual void S18() = 0; virtual void S19() = 0;
	virtual void S20() = 0; virtual void S21() = 0;
	virtual bool IsOccupantGroup(uint32_t group) = 0;   // +0x58
};

class cSC4AdvisorCityPlanning_004121D0 : public cSC4AdvisorBase
{
public:
	cSC4AdvisorCityPlanning_004121D0();                       // 0x00412100
	virtual ~cSC4AdvisorCityPlanning_004121D0();              // 0x00411E70

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x00411810
	virtual bool Init(int32_t id);                   // 0x004118C0
	virtual bool Shutdown();                         // 0x004119F0
	virtual bool Write(cIGZOStream &out);            // 0x00411C80
	virtual bool Read(cIGZIStream &in);              // 0x004123E0
	virtual uint32_t GetGZCLSID();                   // 0x00411800
	virtual bool DoMessage(cIGZMessage2 *msg);       // 0x004121D0
	virtual void update_variables();                 // 0x00412530

	void update_occupant_variables_004121D0();                // 0x00411BC0
	int32_t GetLandmarkCount_004121D0(int32_t key);           // 0x00411F10
	bool HasLandmark_004121D0(int32_t key);                   // 0x00411F50

protected:
	bool mC0;                                         // +0xC0
	int32_t mC4, mC8, mCC;                            // +0xC4 buildings, parks, recreation counts
	std::map<int32_t, int32_t> mD0;                   // +0xD0
};

extern cISC4BuildingDevelopmentSimulator *gBuildingDevelopmentSimulator_004121D0;   // 0x00B43D68

#pragma code_seg(".text$004121D0")
bool cSC4AdvisorCityPlanning_004121D0::DoMessage(cIGZMessage2 *message2)
{
	cRZMessage2Standard *message = reinterpret_cast<cRZMessage2Standard *>(message2);
	int32_t type = message->GetType();
	switch (type)
	{
	case 0xCA8F3DB6:
		if (mUpdateFlags & 1)
			update_occupant_variables_004121D0();
		mUpdateFlags = 0;
		cSC4AdvisorBase::DoMessage(message2);
		break;
	case kSC4MessageInsertOccupant:
	case kSC4MessageRemoveOccupant:
		{
			cISC4SimpleOccupant_004121D0 *occupant = static_cast<cISC4SimpleOccupant_004121D0 *>(message->GetVoid1());
			if (occupant->GetType() == 0x278128A0)
			{
				if (type == (int32_t)kSC4MessageInsertOccupant)
					++mC4;
				else
					--mC4;
				if (occupant->IsOccupantGroup(0x1006))
				{
					if (type == (int32_t)kSC4MessageInsertOccupant)
						++mC8;
					else
						--mC8;
				}
				if (occupant->IsOccupantGroup(0x1006))
				{
					if (type == (int32_t)kSC4MessageInsertOccupant)
						++mCC;
					else
						--mCC;
				}
				if (occupant->IsOccupantGroup(0x150A))
				{
					cRZAutoRefCount<cISC4BuildingOccupant> building;
					cGZPersistResourceKey key;
					if (occupant->QueryInterface(0x87DDA3A9, building.AsPPVoid()))
					{
						cISC4BuildingDevelopmentSimulator *simulator = gBuildingDevelopmentSimulator_004121D0;
						if (simulator && simulator->GetBuildingKeyFromType(building->GetBuildingType(), key))
						{
							std::map<int32_t, int32_t>::iterator it = mD0.find(key.instance);
							if (type == (int32_t)kSC4MessageRemoveOccupant)
							{
								if (it != mD0.end())
									--it->second;
							}
							else
							{
								if (it == mD0.end())
									it = mD0.insert(std::pair<const int32_t, int32_t>(key.instance, 0)).first;
								++it->second;
							}
						}
					}
				}
				if (mUpdateFlags == 0)
					post_self_update(0, 0);
				mUpdateFlags |= 1;
				cSC4AdvisorBase::DoMessage(message2);
			}
			break;
		}
	default:
		return cSC4AdvisorBase::DoMessage(message2);
	}
	return true;
}
#pragma code_seg()
