// cSC4MySim: the events of the city that matter to the Sim, as events of its advisor part, and two questions of the user interface.
#include <math.h>
#include "cIGZCOM.h"
#include "cISC4AdviceSubject.h"
#include "cSC4MySim.h"

cIGZCOM *GZCOM();

struct cSC4ScreenRect_00425F20 { int32_t left, top, right, bottom; };

// cSC4DispatchVehicleView, the vehicles and Sims that are tracked on the screen
class cSC4DispatchVehicleView_00425F20
{
public:
	cSC4ScreenRect_00425F20 *GetLastScreenIconRect(uint32_t handle);   // 0x0046BFA0
};

class cIWindowSystem_00425F20
{
public:
	virtual void vfn_0x00() = 0;
	virtual void vfn_0x04() = 0;
	virtual void vfn_0x08() = 0;
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual void vfn_0x20() = 0;
	virtual void vfn_0x24() = 0;
	virtual void vfn_0x28() = 0;
	virtual void vfn_0x2c() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual void vfn_0x38() = 0;
	virtual void vfn_0x3c() = 0;
	virtual void vfn_0x40() = 0;
	virtual void vfn_0x44() = 0;
	virtual void vfn_0x48() = 0;
	virtual void vfn_0x4c() = 0;
	virtual void vfn_0x50() = 0;
	virtual void vfn_0x54() = 0;
	virtual cSC4DispatchVehicleView_00425F20 *vfn_0x58() = 0;
};

extern cIWindowSystem_00425F20 *DAT_00b43d04;

inline float GetDistance_00426120(float x1, float z1, float x2, float z2)
{
	float dx = x1 - x2;
	float dz = z1 - z2;
	float square = dx * dx;
	square += dz * dz;
	return (float)sqrt(square);
}

#pragma code_seg(".text$00425F20")
bool cSC4MySim::GetCurrentScreenLocationXY(int32_t *x, int32_t *y)
{
	int32_t handle = get_track_handle();
	if (handle != -1)
	{
		cSC4DispatchVehicleView_00425F20 *tracker = DAT_00b43d04->vfn_0x58();
		if (tracker)
		{
			cSC4ScreenRect_00425F20 *rect = tracker->GetLastScreenIconRect(handle);
			if (rect)
			{
				*x = rect->left + (rect->right - rect->left) / 2;
				*y = rect->top + 0x19;
				return true;
			}
		}
	}
	return false;
}

#pragma code_seg(".text$00426060")
void cSC4MySim::DoBuildingAdded(cISC4BuildingOccupant *building)
{
	if (mState && mResidence)
	{
		cRZAutoRefCount<cISC4AdviceSubject> subject;
		if (GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid()))
		{
			int32_t distance = DistanceToOccupant(building->AsOccupant());
			subject->SetObject(building);
			subject->SetData1(distance);
			PushEvent(0xCA4E8986, subject);
		}
	}
}

#pragma code_seg(".text$00426120")
void cSC4MySim::DoFireAdded(float x, float z)
{
	if (mState)
	{
		cRZAutoRefCount<cISC4AdviceSubject> subject;
		if (GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid()))
		{
			subject->SetData1((int32_t)GetDistance_00426120(x, z, mResidencePosition.x, mResidencePosition.z));
			PushEvent(0xEA5E4E89, subject);
		}
	}
}

#pragma code_seg(".text$004261D0")
void cSC4MySim::DoPipeBurst(float x, float z)
{
	if (mState)
	{
		cRZAutoRefCount<cISC4AdviceSubject> subject;
		if (GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid()))
		{
			subject->SetData1((int32_t)GetDistance_00426120(x, z, mResidencePosition.x, mResidencePosition.z));
			PushEvent(0x6A5E598C, subject);
		}
	}
}

#pragma code_seg(".text$00426280")
void cSC4MySim::DoTornado(float x, float z)
{
	if (mState)
	{
		cRZAutoRefCount<cISC4AdviceSubject> subject;
		if (GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid()))
		{
			subject->SetData1((int32_t)GetDistance_00426120(x, z, mResidencePosition.x, mResidencePosition.z));
			PushEvent(0x0A5E8243, subject);
		}
	}
}

#pragma code_seg(".text$00427600")
int32_t cSC4MySim::DistanceToClosest(uint32_t buildingType)
{
	if (mState)
	{
		std::map<uint32_t, int32_t> *distances = mBuildingDistances;
		if (distances)
		{
			std::map<uint32_t, int32_t>::iterator it = distances->find(buildingType);
			if (it != distances->end())
				return (*it).second;
		}
	}
	return -1;
}
#pragma code_seg()
