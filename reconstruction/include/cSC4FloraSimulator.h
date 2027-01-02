#ifndef SC4_CSC4FLORASIMULATOR_H
#define SC4_CSC4FLORASIMULATOR_H

// cSC4FloraSimulator: grows, spreads and removes the trees of a city (0xB8 bytes, 0x006B2940 allocates it). The names of the class, its bases and its
// functions are those of the Mac builds, except where a line says so; the class tables are 0x00AB13C0, 0x00AB13AC and 0x00AB1394.
// The names of the fields are ours. What they are is shown by Init() 0x006B2960, Read() 0x006AFFE0, ReadSimulatorTunableValues() 0x006B00F0 and the
// functions named beside them.
#include <map>
#include <vector>
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4FloraSimulator.h"
#include "cRZRandom.h"
#include "cSC4OccupantFilter.h"
#include "RandomIterator.h"
#include "SC4LoadSave.h"

class cISC4FloraOccupant;
class cISC4LotManager;
class cISC4OccupantManager;
class cISC4Simulator;
class cISC4WeatherSimulator;
class cISTETerrain;

class cSC4FloraSimulator : public cISC4FloraSimulator, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	cSC4FloraSimulator();                                        // 0x006B1880
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006AFC90
	virtual uint32_t AddRef();
	virtual uint32_t Release();   // 0x006B0480
	virtual bool Init();   // 0x006B2960
	virtual bool Shutdown();   // 0x006AFDA0
	virtual bool AddStaticFloraData(cSC4StaticFloraData *data);   // 0x006B3570
	virtual bool AddStaticFloraData(const cGZPersistResourceKey &key, cISCResExemplar *exemplar);   // 0x006B12D0
	virtual cSC4StaticFloraData *GetStaticFloraData(uint32_t type);   // 0x006B1040
	virtual uint32_t GetAllFloraTypes(uint32_t *buffer, uint32_t &count);   // 0x006B0420
	virtual void GetAllFloraTypes(std::vector<uint32_t> &types);   // 0x006B0E90
	virtual void GetAllFloraFamilyTypes(std::vector<uint32_t> &families);   // 0x006B0F10
	virtual bool IsFloraTypeValid(uint32_t type);   // 0x006B0FC0
	virtual bool IsFloraFamilyTypeValid(uint32_t family);   // 0x006B0FF0
	virtual uint32_t GetFloraTypesByFilter(std::hash_set<unsigned long> &types, cISC4FloraTypeFilter *filter);   // 0x006B23A0
	virtual uint32_t GetFloraTypesByFamily(std::hash_set<unsigned long> &types, uint32_t family);   // 0x006B2460
	virtual bool LocationIsOKForNewFlora(uint32_t type, float x, float z, cISC4Occupant *ignoredOccupant);   // 0x006B1C70
	virtual uint32_t GetBestFloraTypeForLocation(float x, float z, float &score);   // 0x006B07B0
	virtual bool AddNewFloraOccupant(cISC4Occupant *occupant);   // 0x006AFC40
	virtual cISC4Occupant *AddNewFloraOccupant(uint32_t type, float *position, bool isForced);   // 0x006B1EA0
	virtual bool DemolishFloraOccupant(cISC4Occupant *occupant, int32_t unknown2);   // 0x006AFC60
	virtual bool DemolishFloraInCellArea(const SC4Rect<int32_t> &cells, int32_t unknown2);   // 0x006B24F0
	virtual bool DemolishFloraInBoundingBox(const float *low, const float *high, int32_t unknown3);   // 0x006B2620
	virtual int64_t GetCostOfOccupantDemolition(cISC4Occupant *occupant, int32_t unknown2);   // 0x006AFC80
	virtual bool KillFloraOccupant(cISC4Occupant *occupant);   // 0x006B1790
	virtual bool SaveObliterated(cIGZPersistDBSegment *segment);   // 0x006B2760
	virtual ~cSC4FloraSimulator();   // 0x006B1990

	virtual bool DoMessage(cIGZMessage2 *message);   // 0x006B2F70
	virtual bool Write(cIGZOStream &stream);   // 0x006AFEE0
	virtual bool Read(cIGZIStream &stream);   // 0x006AFFE0
	virtual uint32_t GetGZCLSID();   // 0x006AFBD0

	void ReadSimulatorTunableValues();                                                     // 0x006B00F0
	void MakeDefaultStaticFloraData(cSC4StaticFloraData *data);                            // 0x006B0220
	int GetElevationIndex(float x, float z, bool isAquatic);                               // 0x006B02E0, 0 to 15 above the sea level, or below it
	static void AddStaticFloraDataStatic(const cGZPersistResourceKey &key, void *simulator);   // 0x006B03B0
	void DoOccupantInserted(cISC4Occupant *occupant, uint32_t occupantType);               // 0x006B04F0
	void PostFloraTypesUpdatedMessage();                                                   // 0x006B05E0
	bool LoadObliterated(cIGZPersistDBSegment *segment);                                   // 0x006B0660
	void LoadAllStandardFloraTypes();                                                      // 0x006B0760
	float GetPropagationScoreForFlora(uint32_t type, float x, float z);                    // 0x006B0900
	bool DropSeed(uint32_t type, float x, float z);                                        // 0x006B0980
	void SimulateExistingFloraOccupant(cISC4FloraOccupant *flora);                         // 0x006B0A80
	uint32_t AdvanceClusterType(uint32_t type1, uint32_t type2);                           // 0x006B0DA0
	static bool StaticShutdown(void *context);                                             // 0x006B1070, our name; registered by Init()
	void DoOccupantRemoved(cISC4Occupant *occupant, uint32_t occupantType);                // 0x006B1190
	void AdjustFloraPositionFromTerrainChange(cISC4Occupant *occupant, cISC4FloraOccupant *flora);   // 0x006B1200
	void RemoveDeadFlora(int count);                                                       // 0x006B15F0, our name
	void DoDailySimulation();                                                              // 0x006B16D0
	void EnableFlora(bool isEnabled);                                                      // 0x006B19E0
	void DoTerrainAltitudeChange(const SC4Rect<int32_t> &cells);                           // 0x006B1AB0
	void DoMonthlySimulation();                                                            // 0x006B2CB0

	// The flora types of the game: shared by all simulators, filled once. mFloraTypeArray and mFloraFamilyMap are candidates in
	// names/mac64_variables.tsv, the other two names are ours.
	static bool mbStaticInitialized;                                    // 0x00B4903C
	static std::vector<uint32_t> mFloraTypeArray;                       // 0x00B49044
	static std::map<uint32_t, cSC4StaticFloraData *> mFloraDataMap;     // 0x00B49050
	static std::map<uint32_t, std::vector<uint32_t> > mFloraFamilyMap;   // 0x00B4905C, the types of each family

	bool isInitialized;                         // +0x0c
	uint32_t refCount;                          // +0x10
	cISC4OccupantManager *occupantManager;      // +0x14
	cISC4WeatherSimulator *weatherSimulator;    // +0x18
	cISC4Simulator *simulator;                  // +0x1c
	cISTETerrain *terrain;                      // +0x20
	cISC4LotManager *lotManager;                // +0x24
	cISC4OccupantFilter *blockingFilter;        // +0x28, a cSC4FloraBlockingOccupantFilter
	bool isFloraEnabled;                        // +0x2c, cheat "on" and "off"
	bool isSimulationEnabled;                   // +0x2d, until the city is established, or with the cheat "propogation"
	bool isPropagationEnabled;                  // +0x2e, set by that cheat
	bool isFloraPreserved;                      // +0x2f, cheat "preserve": flora stays when the terrain changes (0x006B1AB0)
	float citySizeX;                            // +0x30
	float citySizeZ;                            // +0x34
	int32_t cellCountX;                         // +0x38
	int32_t cellCountZ;                         // +0x3c
	uint32_t currentDate;                       // +0x40
	uint32_t updatePeriod;                      // +0x44, months to visit all tracts
	uint32_t tractsPerMonth;                    // +0x48
	uint32_t seedsPerMonth;                     // +0x4c
	uint8_t isLoaded;                           // +0x50, Init() leaves the iterator alone if it is set
	RandomIterator tractIterator;               // +0x54, tracts of 2 x 2 cells
	cRZRandom random;                           // +0x88
	float elevationScale;                       // +0xa0, steps of the elevation index per metre
	SC4OccupantList deadOccupants;              // +0xa4
	float removalDays;                          // +0xa8, removals start when it gets to 1
	float removalsDue;                          // +0xac
	float removalDaysPerDay;                    // +0xb0, 1 / days between removals
	float removalsPerInterval;                  // +0xb4

	struct CheckLayout;
};

struct cSC4FloraSimulator::CheckLayout
{
	typedef char Size[sizeof(cSC4FloraSimulator) == 0xb8 ? 1 : -1];
};

// Lets the occupants through that flora cannot stand on. Init() 0x006B2960 creates it (0x0C bytes, class tables 0x00AB1374 and 0x00AB135C).
class cSC4FloraBlockingOccupantFilter : public cSC4OccupantFilter
{
public:
	virtual bool IsOccupantIncluded(cISC4Occupant *occupant);   // 0x006AFD10
};

#endif
