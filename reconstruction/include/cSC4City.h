#ifndef SC4_CSC4CITY_H
#define SC4_CSC4CITY_H
// cSC4City (Mac cSC4City; clsid 0x8990C372): +0 cISC4City (0xA87620), +4 cIGZMessageTarget2 (0xA8760C), +8 cIGZSerializable (0xA875F4),
// +0xC cGZPersistResource (0xA87590). The names of the members are ours.
#include <list>
#include <vector>
#include "cGZPersistResource.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4City.h"
#include "cRZString.h"

class cIGZIStream;
class cIGZMessage2;
class cIGZOStream;
class cISegWrite;

struct RetainedRecordData { uint32_t type, group, instance; std::vector<char> data; };

class cSC4City : public cISC4City, public cIGZMessageTarget2, public cIGZSerializable, public cGZPersistResource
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
	virtual bool GetOriginalLanguageAndCountry(uint32_t &dwLanguage, uint32_t &dwCountry) const;
	virtual bool GetLastLanguageAndCountry(uint32_t &dwLanguage, uint32_t &dwCountry);
	virtual void GetCitySaveFilePath(cIGZString &szPath) const;
	virtual void SetCitySaveFilePath(const cIGZString &szPath);
	virtual void GetCityName(cIGZString &szName) const;
	virtual void SetCityName(const cIGZString &szName);
	virtual bool GetCityNameChanged() const;
	virtual void SetCityNameChanged(bool bToggle);
	virtual void GetMayorName(cIGZString &szName) const;
	virtual void SetMayorName(const cIGZString &szName);
	virtual void GetCityDescription(cIGZString &szDescription) const;
	virtual void SetCityDescription(const cIGZString &szDescription);
	virtual uint32_t GetBirthDate() const;
	virtual void SetBirthDate(uint32_t dwDate);
	virtual bool GetEstablished() const;
	virtual void SetEstablished(bool bEstablished);
	virtual int32_t GetDifficultyLevel() const;
	virtual void SetDifficultyLevel(int32_t dwLevel);
	virtual void GetWorldPosition(float &fLongitude, float &fLatitude);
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
	virtual cISC4TrafficNetworkMap *GetTrafficNetwork() const;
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
	virtual void PositionToCell(float fX, float fZ, int32_t &cX, int32_t &cZ) const;
	virtual void CellCornerToPosition(int32_t cX, int32_t cZ, float &fX, float &fZ) const;
	virtual void CellCenterToPosition(int32_t cX, int32_t cZ, float &fX, float &fZ) const;
	virtual bool LocationIsInBounds(float fX, float fZ) const;
	virtual bool CellIsInBounds(int32_t cX, int32_t cZ) const;
	virtual bool CellCornerIsInBounds(int32_t cX, int32_t cZ) const;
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
	int32_t mDifficultyLevel;              // +0x28
	bool m2C;                    // +0x2C
	bool mCityNameChanged;       // +0x2D
	uint32_t mCitySerialNumber;  // +0x30
	uint32_t mLastOccupantSerialNumber;        // +0x34
	uint32_t mOriginalLanguage, mOriginalCountry;   // +0x38
	uint32_t mLastLanguage, mLastCountry;      // +0x40
	uint32_t mBirthDate;         // +0x48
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
	// The managers are named after the functions of the interface that return them.
	cISC4Demolition *mDemolitionUtility;             // +0x120
	cISC4DispatchManager *mDispatchManager;          // +0x124
	cISC4HistoryWarehouse *mHistoryWarehouse;        // +0x128
	cISC4OccupantManager *mOccupantManager;          // +0x12C
	cISC4PropManager *mPropManager;                  // +0x130
	cISC4ZoneManager *mZoneManager;                  // +0x134
	cISC4ZoneDeveloper *mZoneDeveloper;              // +0x138
	cISC4LotDeveloper *mLotDeveloper;                // +0x13C
	cISC4TractDeveloper *mTractDeveloper;            // +0x140
	cISC4LotManager *mLotManager;                    // +0x144
	cISC4LotConfigurationManager *mLotConfigurationManager; // +0x148
	cISC4PropDeveloper *mPropDeveloper;              // +0x14C
	cISC4NetworkLotManager *mNetworkLotManager;      // +0x150
	void *unknown_0x154;                             // +0x154 (no getter)
	cISC4Simulator *mSimulator;                      // +0x158
	cISC4AuraSimulator *mAuraSimulator;              // +0x15C
	cISC4BudgetSimulator *mBudgetSimulator;          // +0x160
	cISC4BuildingDevelopmentSimulator *mBuildingDevelopmentSimulator; // +0x164
	cISC4CommercialSimulator *mCommercialSimulator;  // +0x168
	cISC4CrimeSimulator *mCrimeSimulator;            // +0x16C
	cISC4DemandSimulator *mDemandSimulator;          // +0x170
	cISC4FireProtectionSimulator *mFireProtectionSimulator; // +0x174
	cISC4FlammabilitySimulator *mFlammabilitySimulator; // +0x178
	cISC4FloraSimulator *mFloraSimulator;            // +0x17C
	cISC4IndustrialSimulator *mIndustrialSimulator;  // +0x180
	cISC4LandValueSimulator *mLandValueSimulator;    // +0x184
	cISC4NeighborsSimulator *mNeighborsSimulator;    // +0x188
	cISC4OrdinanceSimulator *mOrdinanceSimulator;    // +0x18C
	cISC4PlumbingSimulator *mPlumbingSimulator;      // +0x190
	cISC4PoliceSimulator *mPoliceSimulator;          // +0x194
	cISC4PollutionSimulator *mPollutionSimulator;    // +0x198
	cISC4PowerSimulator *mPowerSimulator;            // +0x19C
	cISC4ResidentialSimulator *mResidentialSimulator; // +0x1A0
	cISC4TrafficSimulator *mTrafficSimulator;        // +0x1A4
	cISC4WeatherSimulator *mWeatherSimulator;        // +0x1A8
	cISC4MySimAgentSimulator *mMySimAgentSimulator;  // +0x1AC
	cISC4CivicBuildingSimulator *mCivicBuildingSimulator; // +0x1B0
	cISC4LandfillDeveloper *mLandfillDeveloper;      // +0x1B4
	cISC4AirportDeveloper *mAirportDeveloper;        // +0x1B8
	cISC4SeaportDeveloper *mSeaportDeveloper;        // +0x1BC
	cISC4ParkManager *mParkManager;                  // +0x1C0
	cISC4DisasterLayer *mDisasterLayer;              // +0x1C4
	cISC4AdvisorSystem *mAdvisorSystem;              // +0x1C8
	cISC4TutorialSystem *mTutorialSystem;            // +0x1CC
	cISC4AutomataManager *mVehicleManager;           // +0x1D0
	cISC4AutomataManager *mPedestrianManager;        // +0x1D4
	cISC4AutomataManager *mAircraftManager;          // +0x1D8
	cISC4AutomataManager *mWatercraftManager;        // +0x1DC
	cISC4AutomataControllerManager *mAutomataControllerManager; // +0x1E0
	cISC4AutomataScriptSystem *mAutomataScriptSystem; // +0x1E4
	cISC4TrafficNetworkMap *mTrafficNetwork;            // +0x1E8
	cISC4CitySituationManager *mCitySituationManager; // +0x1EC
	cISTESurfaceWater *mSurfaceWater;                // +0x1F0
	cISTETerrain *mTerrain;                          // +0x1F4
	cISC424HourClock *m24HourClock;                  // +0x1F8
	cISC4EffectsManager *mEffectsManager;            // +0x1FC
	cISC4NetworkManager *mNetworkManager;            // +0x200
	bool m204;
	std::list<RetainedRecordData> mRecords;   // +0x208
	cSC4City();
	virtual ~cSC4City();
	bool WriteRetainedRecords(class cISegWrite *seg);
};

#endif
