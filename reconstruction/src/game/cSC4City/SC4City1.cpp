// cSC4City (Mac cSC4City; clsid 0x8990C372): +0 cISC4City (0xA87620, 110 slots in header order), +4 cIGZMessageTarget2
// (0xA8760C), +8 cIGZSerializable (0xA875F4), +0xC cGZPersistResource (0xA87590). All five vtables are placed.
#include <algorithm>
#include <stdlib.h>
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZIStream.h"
#include "cIGZMessageServer2.h"
#include "cIGZMessageTarget2.h"
#include "cIGZOStream.h"
#include "cIGZSerializable.h"
#include "cGZPersistResource.h"
#include "cSC4City.h"
#include "cISC4Simulator.h"
#include "cISC4FloraSimulator.h"
#include "cISTETerrain.h"
#include "SC4MessageIDs.h"

class cIGZMessage2;
class cIGZMessage2 : public cIGZUnknown
{
public:
	cIGZMessage2();                    // 0x009134D6
	static void *operator new(unsigned int size);   // 0x009133DA
	char pad[0x2c - 4];
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType() const;
	virtual void SetType(uint32_t type);                 // +0x14
	virtual bool OpEq(const cIGZMessage2 &other) const;
	virtual bool OpLess(const cIGZMessage2 &other) const;
	virtual bool GetHasData1() const;
	virtual uint32_t GetData1() const;
	virtual void *GetVoid1() const;
	virtual void SetData1(uint32_t data);                // +0x2C
	virtual void SetVoid1(void *data);
	virtual bool GetHasData2() const;
	virtual uint32_t GetData2() const;
	virtual void *GetVoid2() const;
	virtual void SetData2(uint32_t data);                // +0x40
	virtual void SetVoid2(void *data);
	virtual bool GetHasData3() const;
	virtual uint32_t GetData3() const;
	virtual void *GetVoid3() const;
	virtual void SetData3(uint32_t data);                // +0x54
	virtual void SetVoid3(void *data);
	virtual bool GetHasData4() const;
	virtual uint32_t GetData4() const;
	virtual void *GetVoid4() const;
	virtual void SetData4(uint32_t data);
	virtual void SetVoid4(void *data);
	virtual bool GetHasString() const;
	virtual bool GetString(uint32_t iid, void **outPtr);
	virtual void SetString(cIGZString *str);
	virtual bool GetHasIGZUnknown() const;
	virtual cIGZUnknown *GetIGZUnknown();
	virtual void SetIGZUnknown(cIGZUnknown *unknown);    // +0x84
};
extern cIGZMessageServer2 *gMessageServer;   // 0x00B43CCC

extern const float gFloatMin;   // 0xA81054

#pragma code_seg(".text$00459300")
bool cSC4City::QueryInterface(uint32_t iid, void **ppv)
{
	switch (iid)
	{
	case 0x66BA4DB5:
	case 1:
	case 0x8990C372:
		*ppv = static_cast<cISC4City *>(this);
		AddRef();
		return true;
	case 0x452294AA:
		*ppv = static_cast<cIGZMessageTarget2 *>(this);
		AddRef();
		return true;
	case 0xE4FDA3D4:
		*ppv = static_cast<cIGZSerializable *>(this);
		AddRef();
		return true;
	}
	return cGZPersistResource::QueryInterface(iid, ppv);
}

#pragma code_seg(".text$00459390")
int32_t cSC4City::GetCitySizeType() const
{
	if (mCellCountX == 0x40)
		return 0;
	return (mCellCountX != 0x80) + 1;
}

#pragma code_seg(".text$00459410")
void cSC4City::CellCornerToPosition(int cX, int cZ, float &fX, float &fZ) const
{
	fX = (float)cX * mCellWidthX;
	fZ = (float)cZ * mCellWidthZ;
}

#pragma code_seg(".text$00459440")
void cSC4City::CellCenterToPosition(int cX, int cZ, float &fX, float &fZ) const
{
	fX = ((float)cX + 0.5f) * mCellWidthX;
	fZ = ((float)cZ + 0.5f) * mCellWidthZ;
}

#pragma code_seg(".text$00459470")
bool cSC4City::LocationIsInBounds(float fX, float fZ) const
{
	return fX >= gFloatMin && fX < mSizeX && fZ >= gFloatMin && fZ < mSizeZ;
}

#pragma code_seg(".text$004594D0")
bool cSC4City::CellIsInBounds(int cX, int cZ) const
{
	return cX >= 0 && cX < mCellCountX && cZ >= 0 && cZ < mCellCountZ;
}

#pragma code_seg(".text$00459500")
bool cSC4City::CellCornerIsInBounds(int cX, int cZ) const
{
	return cX >= 0 && cX <= mCellCountX && cZ >= 0 && cZ <= mCellCountZ;
}

#pragma code_seg(".text$00459530")
uint32_t cSC4City::GetNewOccupantSerialNumber() { return ++mLastOccupantSerialNumber; }

#pragma code_seg(".text$00459540")
bool cSC4City::GetOriginalLanguageAndCountry(uint32_t &dwLanguage, uint32_t &dwCountry) const
{
	dwLanguage = mOriginalLanguage;
	dwCountry = mOriginalCountry;
	return true;
}

#pragma code_seg(".text$00459560")
bool cSC4City::GetLastLanguageAndCountry(uint32_t &dwLanguage, uint32_t &dwCountry)
{
	dwLanguage = mLastLanguage;
	dwCountry = mLastCountry;
	return true;
}

#pragma code_seg(".text$00459580")
void cSC4City::GetCitySaveFilePath(cIGZString &szPath) const
{
	szPath = mSaveFilePath;
}

#pragma code_seg(".text$004595A0")
void cSC4City::SetCitySaveFilePath(const cIGZString &szPath)
{
	cIGZString &dest = mSaveFilePath;
	dest = szPath;
}

#pragma code_seg(".text$004595B0")
bool cSC4City::GetCityNameChanged() const { return mCityNameChanged; }
#pragma code_seg(".text$004595C0")
void cSC4City::SetCityNameChanged(bool bToggle) { mCityNameChanged = bToggle; }

#pragma code_seg(".text$004595D0")
void cSC4City::GetWorldPosition(float &fLongitude, float &fLatitude)
{
	fLongitude = mLongitude;
	fLatitude = mLatitude;
}

#pragma code_seg(".text$004595F0")
void cSC4City::SetWorldPosition(float fLongitude, float fLatitude)
{
	mLongitude = fLongitude;
	if (fLongitude > 180.0f)
		mLongitude = 180.0f;
	if (mLongitude < -180.0f)
		mLongitude = -180.0f;
	mLatitude = fLatitude;
	if (fLatitude > 90.0f)
		mLatitude = 90.0f;
	if (mLatitude < -90.0f)
		mLatitude = -90.0f;
}

#pragma code_seg(".text$00459680")
void cSC4City::SetWorldBaseElevation(float fElevation) { mElevation = fElevation; }

#pragma code_seg(".text$00459690")
int32_t cSC4City::GetWorldHemisphere()
{
	return mLatitude > gFloatMin ? 1 : 2;
}

#pragma code_seg(".text$004596B0")
bool cSC4City::GetEstablished() const { return mEstablished != 0; }

#pragma code_seg(".text$004596C0")
cISTESurfaceWater *cSC4City::GetSurfaceWater() const { return mSurfaceWater; }
#pragma code_seg(".text$004596D0")
cISC424HourClock *cSC4City::Get24HourClock() const { return m24HourClock; }
#pragma code_seg(".text$004596E0")
cISC4AutomataManager *cSC4City::GetAircraftManager() const { return mAircraftManager; }
#pragma code_seg(".text$004596F0")
cISC4TrafficNetworkMap *cSC4City::GetTrafficNetwork() const { return mTrafficNetwork; }
#pragma code_seg(".text$00459700")
cISC4AutomataManager *cSC4City::GetWatercraftManager() const { return mWatercraftManager; }
#pragma code_seg(".text$00459710")
cISC4AutomataControllerManager *cSC4City::GetAutomataControllerManager() const { return mAutomataControllerManager; }
#pragma code_seg(".text$00459720")
cISC4AutomataScriptSystem *cSC4City::GetAutomataScriptSystem() const { return mAutomataScriptSystem; }
#pragma code_seg(".text$00459730")
cISC4DispatchManager *cSC4City::GetDispatchManager() const { return mDispatchManager; }
#pragma code_seg(".text$00459740")
cISC4Simulator *cSC4City::GetSimulator() const { return mSimulator; }
#pragma code_seg(".text$00459750")
cISC4AuraSimulator *cSC4City::GetAuraSimulator() const { return mAuraSimulator; }
#pragma code_seg(".text$00459760")
cISC4BudgetSimulator *cSC4City::GetBudgetSimulator() const { return mBudgetSimulator; }
#pragma code_seg(".text$00459770")
cISC4CommercialSimulator *cSC4City::GetCommercialSimulator() const { return mCommercialSimulator; }
#pragma code_seg(".text$00459780")
cISC4DemandSimulator *cSC4City::GetDemandSimulator() const { return mDemandSimulator; }
#pragma code_seg(".text$00459790")
cISC4LandValueSimulator *cSC4City::GetLandValueSimulator() const { return mLandValueSimulator; }
#pragma code_seg(".text$004597A0")
cISC4NeighborsSimulator *cSC4City::GetNeighborsSimulator() const { return mNeighborsSimulator; }
#pragma code_seg(".text$004597B0")
cISC4PlumbingSimulator *cSC4City::GetPlumbingSimulator() const { return mPlumbingSimulator; }
#pragma code_seg(".text$004597C0")
cISC4PoliceSimulator *cSC4City::GetPoliceSimulator() const { return mPoliceSimulator; }
#pragma code_seg(".text$004597D0")
cISC4PowerSimulator *cSC4City::GetPowerSimulator() const { return mPowerSimulator; }
#pragma code_seg(".text$004597E0")
cISC4ResidentialSimulator *cSC4City::GetResidentialSimulator() const { return mResidentialSimulator; }
#pragma code_seg(".text$004597F0")
cISC4TrafficSimulator *cSC4City::GetTrafficSimulator() const { return mTrafficSimulator; }
#pragma code_seg(".text$00459800")
cISC4WeatherSimulator *cSC4City::GetWeatherSimulator() const { return mWeatherSimulator; }
#pragma code_seg(".text$00459810")
cISC4MySimAgentSimulator *cSC4City::GetMySimAgentSimulator() const { return mMySimAgentSimulator; }
#pragma code_seg(".text$00459820")
cISC4CivicBuildingSimulator *cSC4City::GetCivicBuildingSimulator() const { return mCivicBuildingSimulator; }
#pragma code_seg(".text$00459830")
cISC4DisasterLayer *cSC4City::GetDisasterLayer() const { return mDisasterLayer; }
#pragma code_seg(".text$00459840")
cISC4LandfillDeveloper *cSC4City::GetLandfillDeveloper() const { return mLandfillDeveloper; }
#pragma code_seg(".text$00459850")
cISC4AirportDeveloper *cSC4City::GetAirportDeveloper() const { return mAirportDeveloper; }
#pragma code_seg(".text$00459860")
cISC4SeaportDeveloper *cSC4City::GetSeaportDeveloper() const { return mSeaportDeveloper; }
#pragma code_seg(".text$00459870")
cISC4TractDeveloper *cSC4City::GetTractDeveloper() const { return mTractDeveloper; }
#pragma code_seg(".text$00459880")
cISC4ParkManager *cSC4City::GetParkManager() const { return mParkManager; }
#pragma code_seg(".text$00459890")
cISC4AdvisorSystem *cSC4City::GetAdvisorSystem() const { return mAdvisorSystem; }

// the simulator (slot 29 = in-city-time test, 30 = set; names inferred)

#pragma code_seg(".text$004598F0")
void cSC4City::EnableSave()
{
	if (mSaveDisabled > 0)
		--mSaveDisabled;
}
#pragma code_seg(".text$00459910")
void cSC4City::DisableSave() { ++mSaveDisabled; }
#pragma code_seg(".text$00459920")
bool cSC4City::IsSaveDisabled() { return mSaveDisabled > 0; }
#pragma code_seg(".text$00459930")
void cSC4City::UIIncreaseLockCount() { ++mUILock; }
#pragma code_seg(".text$00459940")
void cSC4City::UIDecreaseLockCount()
{
	if (mUILock > 0)
		--mUILock;
}
#pragma code_seg(".text$00459960")
int32_t cSC4City::UIGetLockCount() { return mUILock; }

#pragma code_seg(".text$004599B0")
uint32_t cSC4City::Release()
{
	if (mRefCount > 1)
		return --mRefCount;
	Shutdown();
	delete this;
	return 0;
}

#pragma code_seg(".text$00459970")
bool cSC4City::SaveObliterated(cIGZPersistDBSegment *seg)
{
	if (mTerrain)
		mTerrain->SaveObliterated(seg);
	if (mFloraSimulator)
		mFloraSimulator->SaveObliterated(seg);
	return true;
}

#pragma code_seg(".text$00459A80")
void cSC4City::SetEstablished(bool bEstablished)
{
	if ((int)bEstablished != (int)(mEstablished != 0))
	{
		mEstablished = bEstablished;
		cIGZMessage2 *msg = new cIGZMessage2;
		if (msg)
			msg->AddRef();
		msg->SetType(bEstablished ? kSC4MessageCityEstablished : kSC4MessageCityObliterated);
		msg->SetVoid1(this);
		msg->SetIGZUnknown(static_cast<cISC4City *>(this));
		gMessageServer->MessageSend(msg);
		mSimulator->SetCityEstablished(bEstablished);
		msg->Release();
	}
}

#pragma code_seg(".text$00459DC0")
void cSC4City::GetCityName(cIGZString &szName) const { szName.FromChar(mCityName.data(), mCityName.size()); }
#pragma code_seg(".text$00459DE0")
void cSC4City::GetMayorName(cIGZString &szName) const { szName.FromChar(mMayorName.data(), mMayorName.size()); }
#pragma code_seg(".text$00459E10")
void cSC4City::GetCityDescription(cIGZString &szDescription) const { szDescription.FromChar(mDescription.data(), mDescription.size()); }

#pragma code_seg(".text$0045A360")
uint32_t cSC4City::GetGZCLSID() { return 0x8990C372; }
#pragma code_seg(".text$0045A370")
float cSC4City::SizeX() const { return mSizeX; }
#pragma code_seg(".text$0045A380")
float cSC4City::SizeZ() const { return mSizeZ; }
#pragma code_seg(".text$0045A390")
float cSC4City::CellWidthX() const { return mCellWidthX; }
#pragma code_seg(".text$0045A3A0")
float cSC4City::CellWidthZ() const { return mCellWidthZ; }
#pragma code_seg(".text$004598A0")
bool cSC4City::IsInCityTimeSimulationMode()
{
	if (mSimulator)
		return !mSimulator->GetSimTime();
	return true;
}

#pragma code_seg(".text$004598C0")
void cSC4City::ToggleSimulationMode()
{
	if (mSimulator)
	{
		if (!mSimulator->GetSimTime())
			mSimulator->SetSimTime(true);
		else
			mSimulator->SetSimTime(false);
	}
}
void __cdecl FUN_00602100(cSC4City *city);
#pragma code_seg(".text$0045A440")
cSC4City::~cSC4City()
{
	Shutdown();
	FUN_00602100(this);
}
#pragma code_seg(".text$0045A780")
void cSC4City::SetCityDescription(const cIGZString &szDescription)
{
	if (mStrD8.empty())
		mStrD8 = mDescription;
	cIGZString &dest = mDescription;
	dest = szDescription;
	if (mDescription.size() > 0x100)
		mDescription.resize(0x100);
}

void __cdecl FUN_005F88D0(cRZString *s, int maxLength);   // 0x005F88D0 (name unknown)

#pragma code_seg(".text$0045A5A0")
void cSC4City::SetCityName(const cIGZString &szName)
{
	if (mStr88.empty())
		mStr88 = mCityName;
	cIGZString &dest = mCityName;
	dest = szName;
	FUN_005F88D0(&mCityName, 0x80);
	cIGZMessage2 *msg = new cIGZMessage2;
	if (msg)
		msg->AddRef();
	msg->SetType(kSC4MessageCityNameChanged);
	msg->SetVoid1(this);
	msg->SetIGZUnknown(static_cast<cISC4City *>(this));
	gMessageServer->MessagePost(msg, false);
	msg->Release();
}

#pragma code_seg(".text$0045A660")
void cSC4City::SetMayorName(const cIGZString &szName)
{
	if (mStrB0.empty())
		mStrB0 = mCityName;   // (as in the original: copies the city name)
	cIGZString &dest = mMayorName;
	dest = szName;
	if (mMayorName.size() > 0x80)
		mMayorName.resize(0x80);
	cIGZMessage2 *msg = new cIGZMessage2;
	if (msg)
		msg->AddRef();
	msg->SetType(kSC4MessageMayorNameChanged);
	msg->SetVoid1(this);
	msg->SetIGZUnknown(static_cast<cISC4City *>(this));
	gMessageServer->MessagePost(msg, false);
	msg->Release();
}
#pragma code_seg()
