#include <algorithm>
#include <list>
#include <vector>
#include <new>
#include <stddef.h>
#include "cS3DVector3.h"
#include "cSC4CitySituationManager.h"

extern float gZeroF_0052AD00;                                 // 0xB227E0
float LengthOfLineSquared_0052AD00(const cS3DVector3 &a, const cS3DVector3 &b);   // 0x5D6F90
typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > OccupantList_0052AD00;
class cISC4Lot_0052AD00
{
public:
	virtual void vfn_0x00_0052AD00(); virtual void vfn_0x04_0052AD00(); virtual void vfn_0x08_0052AD00(); virtual void vfn_0x0c_0052AD00(); virtual void vfn_0x10_0052AD00(); virtual void vfn_0x14_0052AD00();
	virtual void vfn_0x18_0052AD00(); virtual void vfn_0x1c_0052AD00(); virtual void vfn_0x20_0052AD00(); virtual void vfn_0x24_0052AD00(); virtual void vfn_0x28_0052AD00(); virtual void vfn_0x2c_0052AD00();
	virtual void vfn_0x30_0052AD00(); virtual void vfn_0x34_0052AD00(); virtual void vfn_0x38_0052AD00(); virtual void vfn_0x3c_0052AD00(); virtual void vfn_0x40_0052AD00(); virtual void vfn_0x44_0052AD00();
	virtual void vfn_0x48_0052AD00(); virtual void vfn_0x4c_0052AD00(); virtual void vfn_0x50_0052AD00(); virtual void vfn_0x54_0052AD00(); virtual void vfn_0x58_0052AD00(); virtual void vfn_0x5c_0052AD00();
	virtual void vfn_0x60_0052AD00(); virtual void vfn_0x64_0052AD00(); virtual void vfn_0x68_0052AD00(); virtual void vfn_0x6c_0052AD00(); virtual void vfn_0x70_0052AD00(); virtual void vfn_0x74_0052AD00();
	virtual void vfn_0x78_0052AD00(); virtual void vfn_0x7c_0052AD00(); virtual void vfn_0x80_0052AD00(); virtual void vfn_0x84_0052AD00(); virtual void vfn_0x88_0052AD00(); virtual void vfn_0x8c_0052AD00();
	virtual void vfn_0x90_0052AD00(); virtual void vfn_0x94_0052AD00(); virtual void vfn_0x98_0052AD00(); virtual void vfn_0x9c_0052AD00(); virtual void vfn_0xa0_0052AD00(); virtual void vfn_0xa4_0052AD00();
	virtual void vfn_0xa8_0052AD00(); virtual void vfn_0xac_0052AD00(); virtual void vfn_0xb0_0052AD00(); virtual void vfn_0xb4_0052AD00(); virtual void vfn_0xb8_0052AD00(); virtual void vfn_0xbc_0052AD00();
	virtual cISC4Occupant *GetBuilding();            // +0xC0
};
class cISC4TrafficAutomaton_0052AD00 : public cIGZUnknown
{
public:
	cISC4Lot_0052AD00 *GetLot();                              // 0x554EA0, name is a guess
};
class cSC4OccupantFilterByGroupAndDistance_0052AD00 : public cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_0052AD00(); virtual void vfn_0x10_0052AD00(); virtual void vfn_0x14_0052AD00(); virtual void vfn_0x18_0052AD00(); virtual void vfn_0x1c_0052AD00();
	virtual void SetGroups(const std::vector<uint32_t> &groups);   // +0x20
	cSC4OccupantFilterByGroupAndDistance_0052AD00();          // 0x526610
	char pad_0x04[0x18 - 4];
	float minDistanceSquared;                        // +0x18
	cS3DVector3 center;                              // +0x1C
};
class cISC4OccupantManager_0052AD00 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0052AD00(); virtual void vfn_0x10_0052AD00(); virtual void vfn_0x14_0052AD00(); virtual void vfn_0x18_0052AD00(); virtual void vfn_0x1c_0052AD00(); virtual void vfn_0x20_0052AD00();
	virtual void vfn_0x24_0052AD00(); virtual void vfn_0x28_0052AD00(); virtual void vfn_0x2c_0052AD00(); virtual void vfn_0x30_0052AD00(); virtual void vfn_0x34_0052AD00(); virtual void vfn_0x38_0052AD00();
	virtual void vfn_0x3c_0052AD00(); virtual void vfn_0x40_0052AD00(); virtual void vfn_0x44_0052AD00(); virtual void vfn_0x48_0052AD00(); virtual void vfn_0x4c_0052AD00(); virtual void vfn_0x50_0052AD00();
	virtual void vfn_0x54_0052AD00(); virtual void vfn_0x58_0052AD00(); virtual void vfn_0x5c_0052AD00(); virtual void vfn_0x60_0052AD00(); virtual void vfn_0x64_0052AD00(); virtual void vfn_0x68_0052AD00();
	virtual void vfn_0x6c_0052AD00(); virtual void vfn_0x70_0052AD00(); virtual void vfn_0x74_0052AD00(); virtual void vfn_0x78_0052AD00(); virtual void vfn_0x7c_0052AD00(); virtual void vfn_0x80_0052AD00();
	virtual void vfn_0x84_0052AD00(); virtual void vfn_0x88_0052AD00(); virtual void vfn_0x8c_0052AD00();
	virtual bool GetOccupants(OccupantList_0052AD00 *list, const cS3DVector3 *low, const cS3DVector3 *high, cSC4OccupantFilterByGroupAndDistance_0052AD00 *filter, int maxCount);   // +0x90
	virtual void vfn_0x94_0052AD00(); virtual void vfn_0x98_0052AD00(); virtual void vfn_0x9c_0052AD00(); virtual void vfn_0xa0_0052AD00(); virtual void vfn_0xa4_0052AD00(); virtual void vfn_0xa8_0052AD00();
	virtual void vfn_0xac_0052AD00(); virtual void vfn_0xb0_0052AD00(); virtual void vfn_0xb4_0052AD00(); virtual void vfn_0xb8_0052AD00(); virtual void vfn_0xbc_0052AD00();
	virtual void ReleaseOccupantList(OccupantList_0052AD00 *list);   // +0xC0
};
class cISC4VehicleManager_0052AD00
{
public:
	virtual void vfn_0x00_0052AD00(); virtual void vfn_0x04_0052AD00(); virtual void vfn_0x08_0052AD00(); virtual void vfn_0x0c_0052AD00(); virtual void vfn_0x10_0052AD00(); virtual void vfn_0x14_0052AD00();
	virtual void vfn_0x18_0052AD00(); virtual void vfn_0x1c_0052AD00(); virtual void vfn_0x20_0052AD00(); virtual void vfn_0x24_0052AD00(); virtual void vfn_0x28_0052AD00(); virtual void vfn_0x2c_0052AD00();
	virtual void vfn_0x30_0052AD00(); virtual void vfn_0x34_0052AD00(); virtual void vfn_0x38_0052AD00(); virtual void vfn_0x3c_0052AD00(); virtual void vfn_0x40_0052AD00(); virtual void vfn_0x44_0052AD00();
	virtual void vfn_0x48_0052AD00(); virtual void vfn_0x4c_0052AD00(); virtual void vfn_0x50_0052AD00(); virtual void vfn_0x54_0052AD00(); virtual void vfn_0x58_0052AD00(); virtual void vfn_0x5c_0052AD00();
	virtual void vfn_0x60_0052AD00(); virtual void vfn_0x64_0052AD00(); virtual void vfn_0x68_0052AD00(); virtual void vfn_0x6c_0052AD00(); virtual void vfn_0x70_0052AD00(); virtual void vfn_0x74_0052AD00();
	virtual void vfn_0x78_0052AD00(); virtual void vfn_0x7c_0052AD00(); virtual void vfn_0x80_0052AD00();
	virtual void ReleaseAutomatonSet(cSC4CitySituationManager::tAutomatonSet *automata);   // +0x84, name is a guess
};
extern cISC4OccupantManager_0052AD00 *gOccupantManager_0052AD00;       // 0xB43D0C
extern cISC4VehicleManager_0052AD00 *gVehicleManager_0052AD00;       // 0xB43D44
extern const uint32_t kPlayerVehicleGroup_0052AD00;           // 0xA97C10, 0x193A

#pragma code_seg(".text$0052AD00")
cISC4Occupant *cSC4CitySituationManager::FindTarget(bool notify)
{
	if (!activeSituation || !activeAutomaton)
		return 0;
	cRZAutoRefCount<cISC4Occupant> result;
	std::vector<uint32_t> groups;
	GetCurrentTargetGroups(groups);
	cS3DVector3 center(gZeroF_0052AD00), position(gZeroF_0052AD00);
	activeAutomaton->GetPosition(center);
	if (activeSituation->CheckSituationFlag(0x20) && std::find(groups.begin(), groups.end(), kPlayerVehicleGroup_0052AD00) != groups.end())
		result = FindOccupantByGroup(0x193a);
	if (!result)
	{
		float radius = activeSituation->GetMaxTargetDistance();
		float maxDistance = radius * radius;
		float minDistance;
		if (currentTargetIndex > 0)
			minDistance = 0.0f;
		else
		{
			float minRadius = activeSituation->GetMinTargetDistance();
			minDistance = minRadius * minRadius;
		}
		switch (activeSituation->GetSuccessCondition())
		{
		case 1:
		case 3:
		{
			tAutomatonSet automata;
			GetInstancesOfGroup(groups, automata);
			tAutomatonSet::iterator it;
			for (it = automata.begin(); it != automata.end() && !result; ++it)
			{
				cISC4Automaton *automaton = *it;
				if (CanPlayerDrive(automaton))
				{
					automaton->GetPosition(position);
					position.y = center.y;
					float distance = LengthOfLineSquared_0052AD00(position, center);
					if (distance >= minDistance && distance <= maxDistance && pastTargets.count(result) == 0)
						result = automaton->AsOccupant();
				}
			}
			gVehicleManager_0052AD00->ReleaseAutomatonSet(&automata);
			if (!result)
			{
				cRZAutoRefCount<cISC4OccupantManager_0052AD00> manager_0052AD00(gOccupantManager_0052AD00);
				OccupantList_0052AD00 occupants;
				cS3DVector3 low(center.x - radius, -3.402823466e+38f, center.z - radius);
				cS3DVector3 high(center.x + radius, 3.402823466e+38f, center.z + radius);
				cRZAutoRefCount<cSC4OccupantFilterByGroupAndDistance_0052AD00> filter(new cSC4OccupantFilterByGroupAndDistance_0052AD00);
				filter->SetGroups(groups);
				filter->center = center;
				filter->minDistanceSquared = minDistance;
				if (manager_0052AD00->GetOccupants(&occupants, &low, &high, filter, -1) && !occupants.empty())
				{
					OccupantList_0052AD00::iterator it = occupants.begin();
					while (it != occupants.end())
					{
						if (pastTargets.count(*it) != 0)
							it = occupants.erase(it);
						else
							++it;
					}
					result = ChooseRandomOccupant(occupants);
				}
				manager_0052AD00->ReleaseOccupantList(&occupants);
			}
			break;
		}
		case 2:
		{
			cRZAutoRefCount<cISC4TrafficAutomaton_0052AD00> lotOccupant;
			if (activeAutomaton->QueryInterface(0x8b99ee7c, lotOccupant.AsPPVoid()))
			{
				cISC4Lot_0052AD00 *lot = lotOccupant->GetLot();
				if (lot)
					result = lot->GetBuilding();
			}
			break;
		}
		case 4:
			if (scriptFunctions[3] != -2)
				result = CallTargetScriptFunction(scriptFunctions[3], groups);
			break;
		}
	}
	if (notify && result)
		SetTarget(result);
	return result;
}
#pragma code_seg()
