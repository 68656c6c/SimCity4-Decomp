#ifndef SC4_CSC4TRACTDEVELOPER_H
#define SC4_CSC4TRACTDEVELOPER_H

// cSC4TractDeveloper: lets the buildings of one kind grow or decline on a tract of the city (0x188 bytes, 0x0070CAA0). Class name, nested classes and functions
// are names of the Mac build unless marked; for many functions that are not virtual we chose the address by what they do. Virtual functions: class table 0x00AB3118 (16 slots), then 0x00AB3104 (cIGZMessageTarget2) and 0x00AB30EC
// (cIGZSerializable). Names of the fields are ours. They are shown by the constructor (0x0070C900), the destructor (0x0070C750), Init() (0x00707780),
// Shutdown() (0x0070B210), Write() (0x00704B60), Read() (0x00707950) and the functions named beside them.
// Static data, which the sources declare as plain globals: mbStaticInitialized 0x00B4AFC8, sPool 0x00B4AFCC, a vector of unused CandidateLots.
#include <list>
#include <map>
#include <set>
#include <vector>
#include <stddef.h>
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4TractDeveloper.h"
#include "cRZDate.h"
#include "cSC4BuildingDevelopmentSimulator.h"
#include "SC4Rect.h"

class cIGZMessageServer2;
class cISC4City;
class cISC4LandValueSimulator;
class cISC4Lot;
class cISC4LotConfiguration;
class cISC4LotConfigurationFilter;
class cISC4LotConfigurationManager;
class cISC4LotDeveloper;
class cISC4LotManager;
class cISC4PlumbingSimulator;
class cISC4PowerSimulator;
class cISC4TrafficSimulator;
class cISC4ZoneManager;

class cSC4TractDeveloper : public cISC4TractDeveloper, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	// How an attempt ended. The names are ours, after the texts that 0x004CDF80 writes for the numbers.
	enum
	{
		kOutcomeUnknownFailure,
		kOutcomeNothingToReoccupy,
		kOutcomeMonopolyPiece,
		kOutcomeNoLot,
		kOutcomeLotNotReady,
		kOutcomeNoLotConfiguration,
		kOutcomeWrongZone,
		kOutcomeWrongPurpose,
		kOutcomeWrongWealth,
		kOutcomeWrongStyle,
		kOutcomeTooSteep,               // 10
		kOutcomeNoBuildingBigEnough,
		kOutcomeStageTooSmall,
		kOutcomeBuildingsTooBig,
		kOutcomeStageTooBig,
		kOutcomeResidentHasDifferentPurpose,
		kOutcomeResidentHasDifferentWealth,
		kOutcomeNotBiggerThanExistingStage,
		kOutcomeHistorical,
		kOutcomeJustBuiltRecently,
		kOutcomeNotEnoughConstructionResources,   // 20
		kOutcomePoorRoads,
		kOutcomeWrongLandValue,
		kOutcomeNoFireCoverage,
		kOutcomeNoPark,
		kOutcomeNoWater,
		kOutcomeNoPower,
		kOutcomeSuccess,
		kOutcomeCount
	};

	// The functions whose outcomes are counted. The names are ours, after the headings that 0x004CE320 writes (_Grow_, _TOA__, _LPLC_ and so on).
	enum
	{
		kStepGrow,
		kStepTakeOverAbandoned,
		kStepListPossibleLotConfigurations,
		kStepListCandidateLotsExisting,
		kStepListCandidateLotsAggregation,
		kStepListCandidateLotsSubdivision,
		kStepBuild,
		kStepIsLotConfigurationSuitable,
		kStepIsLotSuitable,
		kStepIsAggregationLegal,
		kStepPickBuilding,              // 10
		kStepIsLotConfigurationCompatible,
		kStepIsBuildingCompatible,
		kStepCount
	};

	// Where a building could stand (0xa4 bytes, 0x0070AD20).
	class CandidateLot
	{
	public:
		enum { kReoccupy = 1, kBuildNew, kAggregate, kSubdivide };   // our names, after the texts in 0x004CE440

		CandidateLot();                                     // 0x00707680
		~CandidateLot();                                    // 0x00705D10
		CandidateLot &operator=(const CandidateLot &other);   // 0x00707240

		int32_t action;                 // +0x00, one of the four above
		cISC4Lot *lot;                  // +0x04, 0 for an aggregation
		int32_t cellX;                  // +0x08
		int32_t cellZ;                  // +0x0c
		int32_t facing;                 // +0x10
		uint8_t width;                  // +0x14, along the street
		uint8_t depth;                  // +0x15
		std::set<cISC4Lot *> lots;      // +0x18, that an aggregation replaces, 0x00708700
		int32_t existingCapacity;       // +0x24, 0x007055B0, text in 0x004CE440
		int32_t abandonedCapacity;      // +0x28, the same
		int32_t growthStage;            // +0x2c, the highest of its lots, 0x007055B0
		int32_t wealth;                 // +0x30, the highest of its buildings, 0x007055B0
		float score;                    // +0x34, 0x00705750
		SC4Rect<int32_t> bounds;        // +0x38, 0x00704630
		int32_t field_0x48[9];          // copied as one block, 0x00707240
		uint8_t lotCount;               // +0x6c, number of lots that a subdivision makes, 0x0070A9B0
		// How many cells with such a network touch the top, right, bottom and left side, 0x00705040. The Mac build has vectors of int here, and 0x00705750 converts
		// the numbers as signed ones. They are unsigned here because symbols.txt has tGameVector<int>::resize() at 0x00462960, and the constructor calls 0x006BDF10.
		std::vector<uint32_t> streets;      // +0x70, network types 3 and 11
		std::vector<uint32_t> roads;        // +0x7c, 0 and 10
		std::vector<uint32_t> avenues;      // +0x88, 6
		std::vector<uint32_t> railroads;    // +0x94, 1
		bool isCornerLot;               // +0xa0, 0x00706500
	};

	// One round of Grow() (0x34 bytes, 0x0070AD20). The meaning of the fields is in the texts of 0x004CE440.
	class BuildAttemptRecord
	{
	public:
		bool isNotFussy;                // +0x00
		std::set<cISC4LotConfiguration *> lotConfigurations;   // +0x04
		std::vector<CandidateLot *> candidateLots;   // +0x10, copies that the record owns, 0x00706B60
		cISC4LotConfiguration *chosenLotConfiguration;   // +0x1c
		uint32_t chosenBuildingType;    // +0x20
		int32_t rejectedLandValue;      // +0x24
		int32_t minCapacity;            // +0x28
		int32_t maxCapacity;            // +0x2c
		Outcome outcome;                // +0x30
	};

	// One call of Grow() (0x40 bytes, 0x0070A370). The meaning of the fields is in the texts of 0x004CE440.
	class GrowthAttemptRecord
	{
	public:
		GrowthAttemptRecord() : date(0u) {}

		cRZDate date;                   // +0x00, 0: no attempt yet, 0x00705FA0
		cISC4GrowthDeveloper *developer;   // +0x08
		int32_t tractX;                 // +0x0c
		int32_t tractZ;                 // +0x10
		int32_t population;             // +0x14
		int32_t field_0x18;             // set to 0 in 0x0070D130
		int32_t existingCapacity;       // +0x1c
		int32_t maxCapacity;            // +0x20
		int32_t desirability;           // +0x24
		int32_t wantedCapacity;         // +0x28, 0x0070D130
		int32_t constructionResources;  // +0x2c
		std::list<BuildAttemptRecord> buildAttempts;   // +0x30
		std::vector<std::vector<uint32_t> > outcomeCounts;   // +0x34, first index: kStep..., second index: kOutcome..., 0x0070D130
	};

	// What happened last on a tract (0x80 bytes, 0x0070A370).
	class GrowthRecord
	{
	public:
		GrowthRecord();                                     // 0x0070A370

		GrowthAttemptRecord lastSuccess;   // +0x00, 0x00705E90
		GrowthAttemptRecord lastFailure;   // +0x40, 0x00705FA0
	};

	// What the current call of Grow() works on (0x98 bytes, 0x0070C900). The name of the class is ours.
	class GrowthState
	{
	public:
		GrowthState();                                      // 0x00706390
		~GrowthState();                                     // 0x00706430

		cISC4GrowthDeveloper *developer;   // +0x00 (0x80 in cSC4TractDeveloper)
		int32_t tractX;                 // +0x04
		int32_t tractZ;                 // +0x08
		int32_t growthStage;            // +0x0c (0x8c), the highest that is allowed, 0x00704C00
		cISC4BuildingDevelopmentSimulator::ConstructionProfile profile;   // +0x10 (0x90)
		int32_t existingCapacity;       // +0x34 (0xb4), of the tract
		int32_t wantedCapacity;         // +0x38 (0xb8), from the demand
		int32_t maxWantedCapacity;      // +0x3c (0xbc), the same with mMaxCapacityFactor
		int32_t builtCapacity;          // +0x40 (0xc0), in this call, less the capacity of the buildings that were replaced, 0x0070A9B0
		int32_t lastBuiltCapacity;      // +0x44 (0xc4), of a subdivision, 0x0070A9B0
		bool isNotFussy;                // +0x48 (0xc8), from the second round on: smaller buildings will do, 0x00704C00
		std::set<cISC4Lot *> lots;      // +0x4c (0xcc), 0x00707FB0
		std::set<cISC4LotConfiguration *> lotConfigurations;   // +0x58 (0xd8), 0x00709650
		std::vector<CandidateLot *> candidateLots;   // +0x64 (0xe4)
		cISC4LotConfiguration *chosenLotConfiguration;   // +0x70 (0xf0), 0x00709BA0
		uint32_t chosenBuildingType;    // +0x74 (0xf4), 0x00709BA0
		int32_t rejectedLandValue;      // +0x78 (0xf8), 0x00707A60
		int32_t minCapacity;            // +0x7c (0xfc), of the building, 0x00709BA0
		int32_t maxCapacity;            // +0x80 (0x100)
		std::list<Outcome> *outcomes;   // +0x84 (0x104)
		bool retry;                     // +0x88 (0x108), third argument of Grow(), set in 0x00708110
		std::map<cISC4Lot *, Outcome> lotOutcomes;   // +0x8c (0x10c), results of IsLotSuitable(), 0x00707A60
	};

	// By tract, our name. A class of its own with three functions that are only declared, as in the former private copy: the source of 0x0070CFA0 gets its own
	// operator[] of tGrowthDatabase, which the build drops for 0x0070CE60. That one calls only the copy constructor (0x0070C6A0) and has the others expanded.
	class tTractRecordMap : public std::map<std::pair<int32_t, int32_t>, GrowthRecord>
	{
	public:
		tTractRecordMap();
		tTractRecordMap(const tTractRecordMap &other);
		~tTractRecordMap();
	};
	typedef std::map<int32_t, tTractRecordMap> tGrowthDatabase;   // by developer type, our name

	cSC4TractDeveloper();                                   // 0x0070C900

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x007045B0
	virtual uint32_t AddRef();   // 0x004F7BA0
	virtual uint32_t Release();   // 0x007048B0
	// cISC4TractDeveloper
	virtual bool Init();   // 0x00707780
	virtual bool Shutdown();   // 0x0070B210
	virtual int32_t Grow(const cISC4BuildingDevelopmentSimulator::GrowthProfile &profile, std::list<Outcome> &outcomes, bool &retry);   // 0x0070D130
	virtual int32_t Decline(const cISC4BuildingDevelopmentSimulator::GrowthProfile &profile);   // 0x00709200
	virtual void UpdatePopulation(const cISC4BuildingDevelopmentSimulator::GrowthProfile &profile);   // 0x00706BC0
	virtual uint32_t GetCurrentStyle() const;   // 0x0070C8D0
	virtual const std::vector<uint32_t> &GetActiveStyles() const;   // 0x0070C840
	virtual void SetActiveStyles(const std::vector<uint32_t> &styles);   // 0x00707470
	virtual bool IsUsingAllStylesAtOnce() const;   // 0x0070C850
	virtual void UseAllStylesAtOnce(bool useAll);   // 0x0070C860
	virtual int32_t GetYearsBetweenStyleChanges() const;   // 0x00407BA0
	virtual void SetYearsBetweenStyleChanges(int32_t years);   // 0x0070C880
	virtual ~cSC4TractDeveloper();   // 0x0070C750, slot 15: 0x0070CA80
	// cIGZMessageTarget2
	virtual bool DoMessage(cIGZMessage2 *message);   // 0x007048E0
	// cIGZSerializable
	virtual bool Write(cIGZOStream &stream);   // 0x00704B60, const on the Mac
	virtual bool Read(cIGZIStream &stream);   // 0x00707950
	virtual uint32_t GetGZCLSID();   // 0x007045A0, const on the Mac

	const GrowthAttemptRecord *GetLastSuccessfulBuild(int32_t cellX, int32_t cellZ, std::list<int32_t> developerTypes) const;   // 0x00705E90
	const GrowthAttemptRecord *GetLastFailedBuild(int32_t cellX, int32_t cellZ, int32_t developerType) const;   // 0x00705FA0

	void ReadSimulatorTunableValues();                      // 0x00706FC0
	void ListExistingLots();                                // 0x00707FB0
	Outcome TakeOverAbandoned();                            // 0x0070A3D0
	Outcome ListPossibleLotConfigurations();                // 0x00709650
	Outcome ListCandidateLots_Existing();                   // 0x00708110
	Outcome ListCandidateLots_Aggregation();                // 0x007097E0
	Outcome ListCandidateLots_Subdivision();                // 0x00708C00
	void ScoreCandidateLots();                              // 0x00705750
	Outcome BuildFarm(CandidateLot *candidate);             // 0x0070B640
	Outcome Build(CandidateLot *candidate);                 // 0x0070B440
	Outcome PickBuilding(CandidateLot *candidate);          // 0x00709BA0
	bool PerformAggregation(CandidateLot *candidate, cISC4Lot *&newLot);   // 0x007068E0
	void PerformSubdivision(CandidateLot *candidate);       // 0x0070A9B0
	Outcome IsLotSuitable(cISC4Lot *lot, bool forNewBuilding);    // 0x00707A60
	Outcome IsLotConfigurationSuitable(cISC4LotConfiguration *lotConfiguration);   // 0x00704C00
	Outcome IsLotConfigurationCompatible(cISC4LotConfiguration *lotConfiguration, CandidateLot *candidate, bool needsCorner);   // 0x00706500
	Outcome IsBuildingCompatible(uint32_t buildingType, CandidateLot *candidate);   // 0x00704E00
	bool IsAggregationLegal(CandidateLot *candidate);       // 0x00708700
	bool TestForCornerLot(cISC4LotConfiguration *lotConfiguration, CandidateLot *candidate);   // 0x00705DA0
	void FindExistingCapacity(CandidateLot *candidate);     // 0x007055B0
	void FindNetworks(CandidateLot *candidate);             // 0x00705040
	void GetBoundingRect(CandidateLot *candidate);          // 0x00704630
	void RecordBuildAttempt();                              // 0x0070AD20
	void RecordGrowthAttempt();                             // 0x0070CFA0
	void FreeGrowthDatabase();                              // 0x0070AF60
	void FreeBuildAttempt(BuildAttemptRecord &attempt);     // 0x00706B60
	void FreeGrowthAttempt(GrowthAttemptRecord &attempt);   // 0x0070AF20

	static CandidateLot *NewCandidateLot();                 // 0x00707D90, from sPool
	static void DeleteCandidateLot(CandidateLot *candidate);   // 0x00707320, back to sPool
	static void ClearCandidateList(std::vector<CandidateLot *> &candidates);   // 0x00707370
	static bool CompareCandidateLots(const CandidateLot *left, const CandidateLot *right);   // 0x00704770

	// Our name: the returns of 0x00704C00 and others add one to the counter.
	Outcome CountOutcome(int32_t step, Outcome outcome)
	{
		++mGrowthAttempt.outcomeCounts[step][outcome];
		return outcome;
	}

	bool mbInitialized;                                     // +0x0c
	int32_t mRefCount;                                      // +0x10, 0x007048B0
	cIGZMessageServer2 *mMessageServer;                     // +0x14, the globals from which these are taken are in Init()
	cISC4City *mCity;                                       // +0x18
	cISC4BuildingDevelopmentSimulator *mBuildingDevelopmentSimulator;   // +0x1c
	cISC4LandValueSimulator *mLandValueSimulator;           // +0x20
	cISC4LotConfigurationManager *mLotConfigurationManager;   // +0x24
	cISC4LotDeveloper *mLotDeveloper;                       // +0x28
	cISC4LotManager *mLotManager;                           // +0x2c
	cISC4PlumbingSimulator *mPlumbingSimulator;             // +0x30
	cISC4PowerSimulator *mPowerSimulator;                   // +0x34
	cISC4TrafficSimulator *mTrafficSimulator;               // +0x38
	cISC4ZoneManager *mZoneManager;                         // +0x3c
	// 0x00706FC0 reads the next 14 values from an exemplar. The numbers are those of the properties.
	float mMaxCapacityFactor;                               // +0x40, 0x47E2C500, 1.5 times the wanted capacity may be built, 0x0070D130
	float field_0x44[2];                                    // 0x47E2C501, 0 and 1.2
	float field_0x4c;                                       // 0x47E2C502, 1.5
	float mExistingCapacityWeight;                          // +0x50, 0x47E2C510, 1, for the score of a candidate, 0x00705750
	float mAbandonedCapacityWeight;                         // +0x54, the same, 0.2
	float mAggregationWeight;                               // +0x58, 0x47E2C511, 10, for each lot more than one, only if GetType() of the developer is not 3
	float mSubdivisionWeight;                               // +0x5c, the same, 5, under the same condition
	float mPopulationVariation;                             // +0x60, 0x47E2C530, 0.2, 0x00706BC0
	float mMinVacancy;                                      // +0x64, 0x47E2C531, 0.01 (0.1 in the constructor), share that stays empty in a full lot, 0x00706BC0
	float mMaxVacancy;                                      // +0x68, the same, 0.1
	bool mbMayReplaceLowerWealth;                           // +0x6c, 0x47E2C540, true, 0x00707A60; a new building never replaces residents of higher wealth
	std::vector<uint32_t> mDefaultStyles;                   // +0x70, 0x47E2C550
	int32_t mYearsBetweenStyleChanges;                      // +0x7c, 0x47E2C551, 40
	GrowthState mState;                                     // +0x80
	std::vector<uint32_t> mActiveStyles;                    // +0x118
	uint32_t mCurrentStyleIndex;                            // +0x124
	int32_t mYearsSinceStyleChange;                         // +0x128, 0x007048E0
	bool mbUseOneStyleAtATime;                              // +0x12c, 0x0070C850
	std::map<std::pair<int32_t, int32_t>, cISC4LotConfigurationFilter *> mLotConfigurationFilters;   // +0x130, by wealth and purpose, 0x00709650
	GrowthAttemptRecord mGrowthAttempt;                     // +0x13c, of the current call of Grow(), 0x0070D130
	tGrowthDatabase mGrowthDatabase;                        // +0x17c, only with CheatDebugGrowth(), 0x0070CFA0
};

typedef char cSC4TractDeveloper_size_check[sizeof(cSC4TractDeveloper) == 0x188 ? 1 : -1];
typedef char cSC4TractDeveloper_candidate_check[sizeof(cSC4TractDeveloper::CandidateLot) == 0xa4 ? 1 : -1];
typedef char cSC4TractDeveloper_buildAttempt_check[sizeof(cSC4TractDeveloper::BuildAttemptRecord) == 0x34 ? 1 : -1];
typedef char cSC4TractDeveloper_growthAttempt_check[sizeof(cSC4TractDeveloper::GrowthAttemptRecord) == 0x40 ? 1 : -1];
typedef char cSC4TractDeveloper_state_check[offsetof(cSC4TractDeveloper, mState) == 0x80 ? 1 : -1];
typedef char cSC4TractDeveloper_filters_check[offsetof(cSC4TractDeveloper, mLotConfigurationFilters) == 0x130 ? 1 : -1];
typedef char cSC4TractDeveloper_growthDatabase_check[offsetof(cSC4TractDeveloper, mGrowthDatabase) == 0x17c ? 1 : -1];

#endif
