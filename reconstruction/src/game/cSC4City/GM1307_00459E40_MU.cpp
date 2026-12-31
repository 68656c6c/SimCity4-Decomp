//@@block 00459F30
// near misses for cSC4City_00459E40 (see w26_city1.cpp for the class)
#include <algorithm>
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZIStream.h"
#include "cIGZMessageTarget2.h"
#include "cIGZOStream.h"
#include "cIGZSerializable.h"
#include "cGZPersistResource.h"
#include "cISC4City.h"

class cIGZMessage2;

struct RetainedRecordData_00459E40 { uint32_t type, group, instance; std::vector<char> data; };

#define AT(T, off) (*(T *)((char *)this + (off)))

class cSC4City_00459E40 : public cISC4City, public cIGZMessageTarget2, public cIGZSerializable, public cGZPersistResource
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t GetGZCLSID();
	virtual bool Write(cIGZOStream &s);
	virtual bool Read(cIGZIStream &s);
	virtual bool DoMessage(cIGZMessage2 *msg);
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual uint32_t GetCitySerialNumber() const;
	virtual void SetCitySerialNumber(uint32_t dwSerial);
	virtual uint32_t GetNewOccupantSerialNumber();
	virtual bool GetOriginalLanguageAndCountry(uint32_t& dwLanguage, uint32_t& dwCountry) const;
	virtual bool GetLastLanguageAndCountry(uint32_t& dwLanguage, uint32_t& dwCountry);
	virtual void GetCitySaveFilePath(cIGZString& szPath) const;
	virtual void SetCitySaveFilePath(const cIGZString & szPath);
	virtual void GetCityName(cIGZString& szName) const;
	virtual void SetCityName(const cIGZString & szName);
	virtual bool GetCityNameChanged() const;
	virtual void SetCityNameChanged(bool bToggle);
	virtual void GetMayorName(cIGZString& szName) const;
	virtual void SetMayorName(const cIGZString & szName);
	virtual void GetCityDescription(cIGZString& szDescription) const;
	virtual void SetCityDescription(const cIGZString & szDescription);
	virtual uint32_t GetBirthDate() const;
	virtual void SetBirthDate(uint32_t dwDate);
	virtual bool GetEstablished() const;
	virtual void SetEstablished(bool bEstablished);
	virtual int32_t GetDifficultyLevel() const;
	virtual void SetDifficultyLevel(int dwLevel);
	virtual void GetWorldPosition(float& fLongitude, float& fLatitude);
	virtual void SetWorldPosition(float fLongitude, float fLatitude);
	virtual float GetWorldBaseElevation();
	virtual void SetWorldBaseElevation(float fElevation);
	virtual int32_t GetWorldHemisphere();
	virtual cISC4Demolition *GetDemolitionUtility() const;
	virtual cISC4HistoryWarehouse *GetHistoryWarehouse() const;
	virtual cISC4LotManager *GetLotManager() const;
	virtual cISC4OccupantManager *GetOccupantManager() const;
	virtual cISC4PropManager *GetPropManager() const;
	virtual cISC4ZoneManager *GetZoneManager() const;
	virtual cISC4LotConfigurationManager *GetLotConfigurationManager() const;
	virtual cISC4NetworkManager *GetNetworkManager() const;
	virtual cISC4DispatchManager *GetDispatchManager() const;
	virtual cISC4TrafficNetwork *GetTrafficNetwork() const;
	virtual cISC4PropDeveloper *GetPropDeveloper() const;
	virtual cISC4NetworkLotManager *GetNetworkLotManager() const;
	virtual cISC4AutomataManager *GetVehicleManager() const;
	virtual cISC4AutomataManager *GetPedestrianManager() const;
	virtual cISC4AutomataManager *GetAircraftManager() const;
	virtual cISC4AutomataManager *GetWatercraftManager() const;
	virtual cISC4AutomataControllerManager *GetAutomataControllerManager() const;
	virtual cISC4AutomataScriptSystem *GetAutomataScriptSystem() const;
	virtual cISC4CitySituationManager *GetCitySituationManager() const;
	virtual cISC4Simulator *GetSimulator() const;
	virtual cISC4AuraSimulator *GetAuraSimulator() const;
	virtual cISC4BudgetSimulator *GetBudgetSimulator() const;
	virtual cISC4BuildingDevelopmentSimulator *GetBuildingDevelopmentSimulator() const;
	virtual cISC4CommercialSimulator *GetCommercialSimulator() const;
	virtual cISC4CrimeSimulator *GetCrimeSimulator() const;
	virtual cISC4DemandSimulator *GetDemandSimulator() const;
	virtual cISC4FireProtectionSimulator *GetFireProtectionSimulator() const;
	virtual cISC4FlammabilitySimulator *GetFlammabilitySimulator() const;
	virtual cISC4FloraSimulator *GetFloraSimulator() const;
	virtual cISC4IndustrialSimulator *GetIndustrialSimulator() const;
	virtual cISC4LandValueSimulator *GetLandValueSimulator() const;
	virtual cISC4NeighborsSimulator *GetNeighborsSimulator() const;
	virtual cISC4OrdinanceSimulator *GetOrdinanceSimulator() const;
	virtual cISC4PlumbingSimulator *GetPlumbingSimulator() const;
	virtual cISC4PoliceSimulator *GetPoliceSimulator() const;
	virtual cISC4PollutionSimulator *GetPollutionSimulator() const;
	virtual cISC4PowerSimulator *GetPowerSimulator() const;
	virtual cISC4ResidentialSimulator *GetResidentialSimulator() const;
	virtual cISC4TrafficSimulator *GetTrafficSimulator() const;
	virtual cISC4WeatherSimulator *GetWeatherSimulator() const;
	virtual cISC4MySimAgentSimulator *GetMySimAgentSimulator() const;
	virtual cISC4DisasterLayer *GetDisasterLayer() const;
	virtual cISC4CivicBuildingSimulator *GetCivicBuildingSimulator() const;
	virtual cISC4ParkManager *GetParkManager() const;
	virtual cISC4ZoneDeveloper *GetZoneDeveloper() const;
	virtual cISC4SeaportDeveloper *GetSeaportDeveloper() const;
	virtual cISC4AirportDeveloper *GetAirportDeveloper() const;
	virtual cISC4LandfillDeveloper *GetLandfillDeveloper() const;
	virtual cISC4LotDeveloper *GetLotDeveloper() const;
	virtual cISC4TractDeveloper *GetTractDeveloper() const;
	virtual cISC4AdvisorSystem *GetAdvisorSystem() const;
	virtual cISC4TutorialSystem *GetTutorialSystem() const;
	virtual cISTESurfaceWater *GetSurfaceWater() const;
	virtual cISTETerrain *GetTerrain() const;
	virtual cISC4EffectsManager *GetEffectsManager() const;
	virtual cISC424HourClock *Get24HourClock() const;
	virtual int32_t GetCitySizeType() const;
	virtual bool SetSize(float fX, float fZ);
	virtual float SizeX() const;
	virtual float SizeZ() const;
	virtual float CellWidthX() const;
	virtual float CellWidthZ() const;
	virtual int32_t CellCountX() const;
	virtual int32_t CellCountZ() const;
	virtual void PositionToCell(float fX, float fZ, int& cX, int& cZ) const;
	virtual void CellCornerToPosition(int cX, int cZ, float& fX, float& fZ) const;
	virtual void CellCenterToPosition(int cX, int cZ, float& fX, float& fZ) const;
	virtual bool LocationIsInBounds(float fX, float fZ) const;
	virtual bool CellIsInBounds(int cX, int cZ) const;
	virtual bool CellCornerIsInBounds(int cX, int cZ) const;
	virtual void ToggleSimulationMode();
	virtual bool IsInCityTimeSimulationMode();
	virtual void EnableSave();
	virtual void DisableSave();
	virtual bool IsSaveDisabled();
	virtual void UIIncreaseLockCount();
	virtual void UIDecreaseLockCount();
	virtual int32_t UIGetLockCount();
	virtual bool SaveObliterated(cIGZPersistDBSegment *pSegment);
	// members (offsets from the object start)
	uint32_t mRefCount;          // +0x20
	bool m24;                    // +0x24
	bool mEstablished;           // +0x25
	int32_t m28;                 // +0x28
	bool m2C;                    // +0x2C
	bool mCityNameChanged;       // +0x2D
	uint32_t m30, m34, m38, m3C, m40, m44, m48;
	cRZString mSaveFilePath;     // +0x4C
	cRZString mStr60;            // +0x60
	cRZString mCityName;         // +0x74
	cRZString mStr88;            // +0x88
	cRZString mMayorName;        // +0x9C
	cRZString mStrB0;            // +0xB0
	cRZString mDescription;      // +0xC4
	cRZString mStrD8;            // +0xD8
	float mLongitude, mLatitude, mElevation;   // +0xEC
	uint32_t mSaveDisabled, mUILock;           // +0xF8
	float mSizeX, mSizeZ, mCellWidthX, mCellWidthZ, m110, m114;   // +0x100
	int32_t mCellCountX, mCellCountZ;          // +0x118
	uint32_t p120, p124, p128, p12C, p130, p134, p138, p13C, p140, p144, p148, p14C, p150, p154, p158, p15C, p160, p164, p168, p16C, p170, p174, p178, p17C, p180, p184, p188, p18C, p190, p194, p198, p19C, p1A0, p1A4, p1A8, p1AC, p1B0, p1B4, p1B8, p1BC, p1C0, p1C4, p1C8, p1CC, p1D0, p1D4, p1D8, p1DC, p1E0, p1E4, p1E8, p1EC, p1F0, p1F4, p1F8, p1FC, p200;   // +0x120..+0x200
	bool m204;
	std::list<RetainedRecordData_00459E40> mRecords;   // +0x208
	cSC4City_00459E40();
	virtual ~cSC4City_00459E40();
	bool WriteRetainedRecords(class cISegWrite_00459E40 *seg);
};

inline int CellFloor_00459E40(float v)
{
	float t = (v - 0.5f) + 12582912.0f;
	int i = (int)(*(uint32_t *)&t) + (int)0xB4C00000;
	int j = i + 1;
	if (v == (float)j)
		i = j;
	return i;
}

class cISegWrite_00459E40 : public cIGZUnknown { public: virtual void S3(); virtual void S4(); virtual void S5_00459E40(); virtual void S6_00459E40(); virtual void S7_00459E40(); virtual void S8(); virtual void S9_00459E40(); virtual void S10_00459E40(); virtual void S11_00459E40(); virtual void S12(); virtual void S13_00459E40(); virtual void S14_00459E40(); virtual void S15_00459E40(); virtual void S16(); virtual void S17_00459E40(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28();  virtual void Slot29(const void *key, const void *data, uint32_t size); };

#pragma code_seg(".text$00459E40")
bool cSC4City_00459E40::WriteRetainedRecords(cISegWrite_00459E40 *seg)
{
	std::list<RetainedRecordData_00459E40>::iterator end = mRecords.end();
	for (std::list<RetainedRecordData_00459E40>::iterator it = mRecords.begin(); it != end; ++it)
	{
		RetainedRecordData_00459E40 &r = *it;
		seg->Slot29(&r, r.data.begin(), r.data.size());
	}
	return false;
}
#pragma code_seg()











