#ifndef SC4_CSC4LOTDEVELOPER_H
#define SC4_CSC4LOTDEVELOPER_H
// cSC4LotDeveloper: builds, changes and demolishes the lots of the city; 0x108 bytes. The constructor 0x006C8650 stores the class tables 0x00AB1B98 (+0),
// 0x00AB1B88 (+4) and 0x00AB1B70 (+8). The class name and its bases are from the Mac build and the interface numbers that QueryInterface() answers.
// Names of the functions: the Mac build, unless the line says "our name". The names of the fields are ours; the classes of the pointers
// follow from the Mac names of the variables that Init (0x006CB9A0) copies.
#include <deque>
#include <map>
#include <vector>
#include <stddef.h>
#include <string.h>
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4BuildingOccupant.h"
#include "cISC4LotDeveloper.h"
#include "cSC4ResponseCurve.h"
#include "SC4Rect.h"

class cIGZMessageServer2; class cISC4BuildingDevelopmentSimulator; class cISC4City; class cISC4Demolition; class cISC4FloraSimulator;
class cISC4LotManager; class cISC4OccupantManager; class cISC4PlumbingSimulator; class cISC4PowerSimulator; class cISC4PropManager;
class cISC4TrafficSimulator; class cISTETerrain; class cSC4BlockingLotOccupantFilter; class ScanningIterator;
struct cLotCursor;

// What the buildings of a type have in common. cISC4BuildingOccupant.h only declares it; these are the members that our sources use, the
// names are ours.
class cISC4BuildingOccupant::BuildingProfile
{
public:
	int32_t purpose;                  // 0x006CB260
	int32_t wealth;                   // 0x006C4630
	uint16_t capacity;                // +0x08, for the developer type of the building; as construction resources given back at the end (0x006C3100)
	std::vector<std::map<unsigned long, uint16_t> > capacities;   // +0x0c, number of residents or workers for each developer type (0x006C05A0)
	bool scaled;   // +0x18, several developer types of one map can share the building (0x006C0640)
};

class cSC4LotDeveloper : public cISC4LotDeveloper, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	cSC4LotDeveloper();   // 0x006C8650

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006C3B80
	virtual uint32_t AddRef();   // 0x004F7BA0
	virtual uint32_t Release();   // 0x006C49D0
	virtual bool Init();   // 0x006CB9A0
	virtual bool Shutdown();   // 0x006C7380
	virtual int32_t GetSimulatorType();   // 0x006C3C40
	virtual bool StartConstruction(cISC4Lot *pLot, cISC4LotConfiguration *pConfig, uint32_t, bool);   // 0x006CC490
	virtual bool ConstructDefaultLot(cISC4Lot *pLot, cISC4LotConfiguration *pConfig, uint32_t, bool);   // 0x006CCEF0
	virtual bool AbandonBuilding(cISC4Lot *pLot, int32_t nVacateReason);   // 0x006C3D30
	virtual bool ReoccupyBuilding(cISC4Lot *pLot, int32_t nDeveloperType);   // 0x006C3D50
	virtual bool ChangeBuilding(cISC4Lot *pLot, uint32_t);   // 0x006C5210
	virtual bool RemoveBuildingZotProp(cISC4Lot *pLot);   // 0x006CB940
	virtual bool StartDemolishLot(cISC4Lot *pLot);   // 0x006CC1D0
	virtual void EndDemolishLot(cISC4Lot *pLot);   // 0x006C90A0
	virtual bool ExplodeLot(cISC4Lot *pLot, bool bBurnt);   // 0x006CC250
	virtual float GetTerrainAltitudeByVertex(int32_t nX, int32_t nZ, bool);   // 0x006C4310
	virtual float GetLowestOrHighestAreaAltitude(const SC4Rect<int32_t> &, bool, bool);   // 0x006C5620
	virtual float GetLowestOrHighestAreaAltitude(const SC4Rect<float> &, bool, bool);   // 0x006C56C0
	virtual float GetAverageAreaAltitude(const SC4Rect<int32_t> &, bool);   // 0x006C5B70
	virtual int32_t LevelAreaInternalVertices(const SC4Rect<int32_t> &, float, bool, bool, cISC4Lot *);   // 0x006C43D0
	virtual int32_t LevelBorderingVertices(const SC4Rect<int32_t> &, float, bool, cISC4Lot *);   // 0x006C44B0
	virtual int32_t AttemptAreaLevelling(const SC4Rect<int32_t> &, float, bool, bool, float, cISC4Lot *);   // 0x006C44F0
	virtual bool GetOccupantCellCoverage(cISC4Occupant *pOccupant, SC4Rect<int32_t> &sCoverage);   // 0x006C4590
	virtual bool IsAreaDeveloped(const SC4Rect<int32_t> &rect);   // 0x005DEB40
	virtual bool IsLotDeveloped(cISC4Lot *pLot);   // 0x006C5C00
	virtual bool IsAreaFlat(const SC4Rect<int32_t> &sBounds, bool);   // 0x006C5C30
	virtual bool IsLotFlat(cISC4Lot *pLot, bool);   // 0x006C5CC0
	virtual float GetAreaAltitudeRange(const SC4Rect<int32_t> &sBounds, bool);   // 0x006C5CF0
	virtual float GetLotAltitudeRange(cISC4Lot *pLot, bool);   // 0x006C5D90
	virtual float GetAreaSlope(const SC4Rect<int32_t> &sBounds, bool);   // 0x006C5DC0
	virtual float GetLotSlope(cISC4Lot *pLot, bool);   // 0x006C5F20
	virtual float GetOccupantSlope(cISC4Occupant *pOccupant, bool);   // 0x006C5F50
	virtual int64_t GetLotDevelopmentCost(const SC4Rect<int32_t> &sBounds);   // 0x006C5F80
	virtual void RemoveLotFromItsBusinessUnit(cISC4Lot *pLot);   // 0x006C7320
	virtual void UpdateTravelDesignates(cISC4BusinessUnit *&pUnit);   // 0x006CB4D0
	virtual void UpdateTravelPopulations(cISC4BusinessUnit *pUnit);   // 0x006C6340
	virtual bool NeedsAnchorBuilding(const SC4Rect<int32_t> &sBounds, int32_t nPurpose);   // 0x006C7A70
	virtual bool UpdateLotElements(cISC4Lot *pLot, uint32_t);   // 0x006CC880
	virtual cISC4Occupant *GetFirstBuilding(cISC4Lot *pLot);   // 0x006C9100
	virtual bool GetPositionForLotConfigurationObject(cISC4Lot *pLot, cISC4LotConfiguration *pConfig, cSC4LotConfigurationObject *pObject, float *, int32_t &);   // 0x006C4EF0
	virtual bool GetPositionForBuilding(cISC4Lot *pLot, float *, int32_t &);   // 0x006C3CF0
	virtual bool GetLotBaseTextureOccupant(cISC4Lot *pLot, cISC4LotBaseTextureOccupant *&pOccupant, bool);   // 0x006C41A0
	virtual bool GetBoundaryLotTexture(cISC4LotDeveloper::BoundaryType *pType, uint32_t &, uint8_t &, bool &);   // 0x006C6CF0
	virtual void SetEmptyLotBaseTexture(cISC4Lot *pLot);   // 0x006CC970
	virtual void SetNormalLotBaseTexture(cISC4Lot *pLot, cISC4LotConfiguration *pConfig, bool);   // 0x006CA8A0
	virtual bool UpdateLotBaseTextureOccupant(cISC4Lot *pLot, bool);   // 0x006C4290
	virtual bool GetForceEmptyLotBaseTextures();   // 0x006AAF40
	virtual void SetForceEmptyLotBaseTextures(bool bFlag);   // 0x006C77D0
	virtual void *GetFoundationByOccupant(cISC4Occupant *pOccupant);   // 0x006C3E10
	virtual void *GetFoundationByStandardCityCell(int32_t, int32_t nX, int32_t nZ);   // 0x006C9480
	virtual void *GetFoundationByPosition(int32_t, float fX, float fZ);   // 0x006C95E0
	virtual void *GetLotFoundation(cISC4Lot *pLot);   // 0x006C3E70
	virtual bool RemoveFoundation(int32_t, float, float);   // 0x006C54E0
	virtual bool RemoveLotFoundation(int32_t cellX, int32_t cellZ);   // 0x006C3EB0
	virtual bool AddLotFoundation(cISC4Lot *pLot, uint32_t, bool, bool, bool);   // 0x006C8AB0
	virtual bool AddLotFoundation(cISC4Lot *pLot, cISC4LotConfiguration *pConfig, bool, bool, bool);   // 0x006C5460
	virtual bool IsLotObjectFoundationRequired(float *, float *);   // 0x006C5590
	virtual bool IsLotObjectFoundationRequired(cISC4Occupant *pOccupant);   // 0x006C3FF0
	virtual bool AddBuildingFoundation(cISC4BuildingOccupant *pOccupant, uint32_t);   // 0x006C4020
	virtual bool AddBuildingFoundation(cISC4BuildingOccupant *pOccupant, cISC4LotConfiguration *pConfig);   // 0x006C40E0
	virtual bool RemoveBuildingFoundation(cISC4Occupant *pOccupant);   // 0x006C4150
	virtual bool UpdateLotFoundation(cISC4Lot *pLot);   // 0x006C3F80
	virtual bool UpdateLotRetainingWalls(cISC4Lot *pLot);   // 0x006C4190
	virtual cISC4Occupant *CreateLotProp(cISC4Lot *pLot, uint32_t, uint32_t);   // 0x006C6230
	virtual bool GetLotConfigurationObjectOccupant(cISC4Lot *pLot, uint32_t, cISC4Occupant *&pOccupant);   // 0x006CB760
	virtual ~cSC4LotDeveloper();   // 0x006C7280

	virtual bool DoMessage(cIGZMessage2 *pMessage);   // 0x006CD940
	virtual bool Write(cIGZOStream &stream);   // 0x006C66F0
	virtual bool Read(cIGZIStream &stream);   // 0x006CD120
	virtual uint32_t GetGZCLSID();   // 0x006C3B00

	void ClearLotBuildings(cISC4Lot *pLot, int32_t state, bool removeFoundation, uint32_t);   // 0x006C3C50
	bool RemoveLotFoundation(cISC4Lot *pLot);   // 0x006C3F30, an overload of slot 53
	void GetCornerAltitudes(const SC4Rect<int32_t> &area, float *altitudes, bool) const;   // 0x006C4360
	int32_t TestCondition(cISC4Lot *pLot, int32_t, int32_t);   // 0x006C4630
	bool TestDesirability(cISC4Lot *pLot, int32_t, int32_t);   // 0x006C47C0
	void ReadSimulatorTunableValues();   // 0x006C4A20
	float PickLotFoundationAltitude(cISC4Lot *pLot, float lowest, float highest, float *corners);   // 0x006C5360
	uint32_t PickLotBaseTextureForLot(cISC4Lot *pLot, const std::vector<uint32_t> &ids);   // 0x006C60C0
	cISC4Occupant *SelectAndCreateLotProp(cISC4Lot *pLot, uint32_t);   // 0x006C6D70
	float GetLotFoundationBottomAltitude(cISC4Lot *pLot);   // 0x006C7630
	void UpdateSurroundingLotFoundations(cISC4Lot *pLot);   // 0x006C7720
	void AddLotProps(cISC4Lot *pLot, cISC4LotConfiguration *pConfig, bool);   // 0x006C7860
	void DoOccupantRemoved(cISC4Occupant *pOccupant);   // 0x006C8830, our name after the message 0x99EF1143
	void ClearLot(cISC4Lot *pLot);   // 0x006C8A20
	void DoOccupantInserted(cISC4Occupant *pOccupant);   // 0x006C8F80, our name after the message 0x99EF1142
	bool RemoveLotProps(cISC4Lot *pLot, uint32_t id);   // 0x006C9780, our name: removes the props of the lot whose property 0x48E95539 is id
	void AddBuildingZotProp(cISC4Lot *pLot, uint32_t resource, uint32_t id);   // 0x006C98C0
	void RemoveBuildingZotProp(cISC4Lot *pLot, uint32_t id);   // 0x006C9A40
	void AddNetworkConnectionNodes(cISC4Lot *pLot, cISC4LotConfiguration *pConfig, bool);   // 0x006C9C80, for the objects of type 7 in the configuration
	void RemoveNetworkConnectionNodes(cISC4Lot *pLot);   // 0x006C9FB0
	void InitBoundaryRules();   // 0x006CA160
	void RemoveLotBaseTexture(cISC4Lot *pLot);   // 0x006CAAF0, our name
	bool TestTravel(cISC4Lot *pLot, const cISC4BuildingOccupant::BuildingProfile &profile, int32_t, int32_t);   // 0x006CAFC0
	void PickUnitToJoin(cISC4Lot *pLot);   // 0x006CB260
	void DoAnimationTick(uint32_t seconds);   // 0x006CBD60
	void SwitchNightChangeBuildings(int32_t mode);   // 0x006CBE50, our name
	void DoPowerChanged(const SC4Rect<int32_t> &area);   // 0x006CBF40
	void AddLotFlora(cISC4Lot *pLot, cISC4LotConfiguration *pConfig, bool);   // 0x006CD2B0
	bool UpdateLot(cISC4Lot *pLot);   // 0x006CD3A0
	bool DoDailySimulation();   // 0x006CD770

	// one pass of DoDailySimulation over the lots; the constructor clears it as a block
	struct DailyPass
	{
		enum State { kStart = 0, kRunning = 1, kFinished = 3 };
		int32_t state;
		cLotCursor *cursor;
		int32_t lotsUpdated;
		bool field_0x0C;               // mFlag_0x5D at the start of the pass
		bool field_0x0D;               // mFlag_0x5E at the start of the pass
		bool field_0x0E;
		ScanningIterator *blockIterator;
		DailyPass() { memset(this, 0, sizeof(*this)); }
	};
	struct BoundaryRule { int32_t field_0x00, field_0x04; };
	struct FlatnessLimits { float altitude, slope; FlatnessLimits() : altitude(1.0f), slope(1.0f) {} };
	struct FoundationTypes { uint32_t lot, building; FoundationTypes() : lot(0x890b7312), building(0x890b7312) {} };

	bool mInitialized;                                                    // +0x0C
	int32_t mRefCount;                                                    // +0x10
	cIGZMessageServer2 *mMessageServer;                                   // +0x14
	cISC4BuildingDevelopmentSimulator *mBuildingDevelopmentSimulator;     // +0x18
	cISC4City *mCity;                                                     // +0x1C
	cISC4Demolition *mDemolition;                                         // +0x20
	cISC4LotManager *mLotManager;                                         // +0x24
	cISC4OccupantManager *mOccupantManager;                               // +0x28
	cISC4PlumbingSimulator *mPlumbingSimulator;                           // +0x2C
	cISC4PropManager *mPropManager;                                       // +0x30
	cISC4PowerSimulator *mPowerSimulator;                                 // +0x34
	cISC4FloraSimulator *mFloraSimulator;                                 // +0x38
	cISTETerrain *mTerrain;                                               // +0x3C
	int32_t mVertexCountX;                                                // +0x40
	float mCitySizeX;                                                     // +0x44
	float mCitySizeZ;                                                     // +0x48
	int32_t mCellCountZ;                                                  // +0x4C
	int32_t mCellCountX;                                                  // +0x50
	cISC4TrafficSimulator *mTrafficSimulator;                             // +0x54
	cSC4BlockingLotOccupantFilter *mLotFilter;                            // +0x58
	bool mForceEmptyLotBaseTextures;                                      // +0x5C
	bool mFlag_0x5D;                                                      // +0x5D and +0x5E are requests for the next daily pass
	bool mFlag_0x5E;
	bool mHasDemand;                                                      // +0x5F
	uint32_t field_0x60;                                                  // +0x60, a simulator date number
	std::deque<cISC4BuildingOccupant *> mNightChangeBuildings;            // +0x64
	std::deque<cISC4BuildingOccupant *>::iterator mNextNightChange;       // +0x8C
	int32_t mNightMode;                                                   // +0x9C
	uint32_t field_0xA0;                                                  // +0xA0, 8 unless the tuning exemplar has another value
	uint32_t field_0xA4;                                                  // +0xA4, 200, likewise
	bool field_0xA8;
	DailyPass mDailyPass;                                                 // +0xAC
	uint16_t field_0xC0;                                                  // +0xC0, days, 90, likewise
	float field_0xC4;                                                     // +0xC4, 0.6, likewise
	float field_0xC8;                                                     // +0xC8, 0.4, likewise
	float field_0xCC;                                                     // +0xCC, 0.2, likewise
	FlatnessLimits mFlatnessLimits;                                       // +0xD0, 1 and 1, likewise: the largest altitude difference in a flat area (0x006C5C30), the largest slope below a building (0x006C5210)
	FoundationTypes mDefaultFoundation;                                   // +0xD8, likewise: used when the lot configuration or the building names no foundation
	bool field_0xE0;                                                      // +0xE0 and +0xE1, true, likewise
	bool field_0xE1;
	float mLevellingTolerance;                                            // +0xE4, 0, likewise: vertices that are not higher than this above the new altitude stay (0x006C43D0)
	float mMaxLevellingSlope;                                             // +0xE8, 0, likewise: steeper areas are not levelled (0x006C44F0)
	cSC4ResponseCurve mResponseCurve;                                     // +0xEC
	std::map<uint32_t, BoundaryRule> mBoundaryRules;                      // +0xFC
};

struct cSC4LotDeveloperLayout   // checks at compile time, no code
{
	typedef char AtTerrain[offsetof(cSC4LotDeveloper, mTerrain) == 0x3C ? 1 : -1];
	typedef char AtDailyPass[offsetof(cSC4LotDeveloper, mDailyPass) == 0xAC ? 1 : -1];
	typedef char AtFlatnessLimits[offsetof(cSC4LotDeveloper, mFlatnessLimits) == 0xD0 ? 1 : -1];
	typedef char AtResponseCurve[offsetof(cSC4LotDeveloper, mResponseCurve) == 0xEC ? 1 : -1];
	typedef char Size[sizeof(cSC4LotDeveloper) == 0x108 ? 1 : -1];
};

#endif
