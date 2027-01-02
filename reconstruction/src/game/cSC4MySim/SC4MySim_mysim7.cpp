// Small functions of cSC4MySim and of cSC4MySimAgentSimulator (class ID 0x29E37DEC).
#include "cISC4ResidentialSimulator.h"
#include "cSC4MySim.h"

extern cISC4ResidentialSimulator *gResidentialSimulator;   // 0x00B43DA4

struct OStrmW : cIGZUnknown
{
	virtual void pad03() = 0;
	virtual void pad04() = 0;
	virtual void pad05() = 0;
	virtual void pad06() = 0;
	virtual bool SetUint16(int v) = 0;
	virtual void pad08() = 0;
	virtual void pad09() = 0;
	virtual void pad0a() = 0;
	virtual void pad0b() = 0;
	virtual void pad0c() = 0;
	virtual void pad0d() = 0;
	virtual void pad0e() = 0;
	virtual void pad0f() = 0;
	virtual void pad10() = 0;
	virtual void pad11() = 0;
	virtual bool GetError() = 0;
};

// cSC4MySimAgentSimulator: three interface bases at +0, +4, +8
struct AB0 { virtual void a0() = 0; virtual void AddRef() = 0; };
struct AB1 { virtual void a1() = 0; };
struct AB2 { virtual void a2() = 0; };
struct AgentSim : AB0, AB1, AB2
{
	virtual void a0() {}
	virtual void AddRef();
	bool QueryInterface(uint32_t iid, void **out);
	bool Write(OStrmW *out);
	int Fn42E410();
};

// The deleting destructor, which cl writes itself where it puts the class table. Here it is an ordinary function.
struct cSC4MySimDelete_0042AA20 : public cSC4MySim
{
	void *Delete(uint32_t flags);
};

#pragma code_seg(".text$0042AA20")
void *cSC4MySimDelete_0042AA20::Delete(uint32_t flags)
{
	static_cast<cSC4MySim *>(this)->cSC4MySim::~cSC4MySim();
	if (flags & 1)
		delete (void *)this;
	return this;
}
#pragma code_seg(".text$0042C020")
void cSC4MySim::DoBuildingChanged(cISC4BuildingOccupant *building)
{
	if (mState)
	{
		if (building == mResidence || building == mJob)
			UpdateVariables();
	}
}

#pragma code_seg(".text$0042C050")
void cSC4MySim::QuitJob()
{
	if (mState)
	{
		if (mJob)
		{
			ReturnHome();
			mJob = 0;
		}
		else if (mJobCity)
		{
			mJobCity = 0;
			mJobCityX = 0;
			mJobCityZ = 0;
		}
		if (mState != 5)
			mState = 2;
		UpdateVariables();
	}
}

#pragma code_seg(".text$0042CA30")
void cSC4MySim::Retire()
{
	if (mState)
	{
		QuitJob();
		mRetired = true;
		mTrackHandle = mDispatch->mTrackHandle;
	}
}

#pragma code_seg(".text$0042CA60")
// A child takes the place of the Sim, in the next generation.
void cSC4MySim::Spawn()
{
	if (mState)
	{
		mGeneration++;
		mRetired = false;
		mNameWithGeneration = 0;
		mAge = gResidentialSimulator->GetAverageNewAgeByWealth(mWealth);
		QuitJob();
		StartGhostEffect();
		SendMySimsChangedMessage();
	}
}

#pragma code_seg(".text$0042CAD0")
void cSC4MySim::IncreaseWealth()
{
	if (mState)
	{
		int32_t wealth = mWealth;
		if (wealth < 3)
		{
			mWealth = wealth + 1;
			QuitJob();
			FindNewResidence();
		}
	}
}

#pragma code_seg(".text$0042E300")
uint32_t AgentSim_GetGZCLSID()
{
	return 0x29E37DEC;
}

#pragma code_seg(".text$0042E310")
bool AgentSim::QueryInterface(uint32_t iid, void **out)
{
	*out = 0;
	switch (iid)
	{
	case 1:
		*out = static_cast<AB0 *>(this);
		AddRef();
		return true;
	case 0x452294AA:
		*out = static_cast<AB1 *>(this);
		AddRef();
		return true;
	case 0xA9E37EBB:
		*out = static_cast<AB0 *>(this);
		AddRef();
		return true;
	case 0xE4FDA3D4:
		*out = static_cast<AB2 *>(this);
		AddRef();
		return true;
	}
	return false;
}

#pragma code_seg(".text$0042E440")
bool AgentSim::Write(OStrmW *out)
{
	out->SetUint16(1);
	return !out->GetError();
}
#pragma code_seg()
