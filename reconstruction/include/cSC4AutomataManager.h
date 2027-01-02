#ifndef SC4_CSC4AUTOMATAMANAGER_H
#define SC4_CSC4AUTOMATAMANAGER_H

// cSC4AutomataManager (0xa88 bytes): creates, moves and removes the automata of one kind. The managers of the vehicles, pedestrians, aircraft and watercraft
// derive from it. SC4000/SC4Automata/source/SC4Automata.cpp in the Mac builds, which give the names of the functions.
// Order of the virtual functions: class tables 0x00A95880 (68 slots), 0x00A95870, 0x00A95858 and 0x00A95848.
// Names of the fields are ours. They are shown by the constructor (0x005125E0) and the functions named beside them.
#include <stddef.h>
#include <hash_map>
#include <hash_set>
#include <list>
#include <map>
#include <vector>
#include "cGZPersistResourceKey.h"
#include "cIGZMessageTarget.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4AutomataManager.h"
#include "cRZRandom.h"
#include "cRZString.h"
#include "cS3DVector3.h"
#include "SC4Rect.h"

class cISC4AutomataController;
class cISC4AutomataControllerManager;
class cISC4AutomataScriptSystem;
class cISC4BuildingOccupant;
class cISC4NetworkOccupant;
class cISC4Occupant;
class cISC4TrafficNetworkMap;
class cISCResExemplar;
struct cSC4ViewFilterInformation;

// Where a vehicle starts or is sent to (0x14 bytes), TranslateDispatchLocation().
class cISC4AutomataManager::tDispatchLocation
{
public:
	tDispatchLocation() {}
	tDispatchLocation(const cS3DVector3 &point);   // 0x00469740, type 1
	tDispatchLocation(cISC4Occupant *target) : type(0), occupant(target) {}

	int32_t type;                                 // +0x00, 0 to 3: which of the four below
	union
	{
		cISC4Occupant *occupant;
		struct { float x, y, z; } position;
		struct { int32_t x, z; } cell;
		struct { int32_t x1, z1, x2, z2; } cells;
	};
};

// One kind of automaton (0x6c bytes), read from its exemplar by InitExemplarData().
class cISC4AutomataManager::tExemplarData
{
public:
	tExemplarData();   // 0x0050CB40

	uint32_t networkMask;                         // +0x00, compared with the three masks of TileInfo, ChooseRandomExemplar()
	uint32_t rotationMask;                        // +0x04
	uint32_t typeMask;                            // +0x08
	uint32_t layerMask;                           // +0x0c
	cGZPersistResourceKey modelKey;               // +0x10
	cRZString name;                               // +0x1c
	cISCResExemplar *exemplar;                    // +0x30
	bool alwaysVisible;                           // +0x34, sets flag 0x100000 of the automaton
	uint32_t field_0x38;
	uint32_t groups[10];                          // +0x3c
	uint8_t groupCount;                           // +0x64
	uint32_t automataGroup;                       // +0x68
};

// tAutomatonPtrHash in the Mac builds, where it is a part of cISC4AutomataManager.
struct tAutomatonPtrHash
{
	size_t operator()(cISC4Automaton *automaton) const { return reinterpret_cast<size_t>(automaton); }
};

class cSC4AutomataManager : public cISC4AutomataManager, public cIGZMessageTarget, public cIGZSerializable, public cIGZMessageTarget2
{
public:
	typedef std::hash_set<cISC4Automaton *, tAutomatonPtrHash> tAutomatonSet;

	cSC4AutomataManager();   // 0x005125E0

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x00505480
	virtual uint32_t AddRef();   // 0x00505510
	virtual uint32_t Release();   // 0x00507B50

	// cISC4AutomataManager
	virtual bool Init();   // 0x005066B0
	virtual bool Shutdown();   // 0x005110A0
	virtual bool Activate(bool activate);   // 0x0050A6B0
	virtual bool IsActive() const;   // 0x004FBBE0
	virtual bool AddAutomaton(cISC4Automaton *automaton);   // 0x0050F790
	virtual bool RemoveAutomaton(cISC4Automaton *automaton, bool now);   // 0x0050C990
	virtual void Pause();   // 0x004FBBF0
	virtual void Resume();   // 0x004FBC00
	virtual bool IsPaused() const;   // 0x004FBC10
	virtual uint32_t GetAutomataCount() const;   // 0x00698CF0
	virtual bool IsDrivingMode() const;   // 0x00506940
	virtual uint32_t GetMinZoom() const;   // 0x004FBC20
	virtual cISC4Automaton *CreateAutomaton(uint32_t group, const cS3DVector3 &position, uint32_t flags, const cGZPersistResourceKey &modelKey, cIGZMessageTarget2 *callback, uint8_t priority, const cS3DVector3 *direction);   // 0x00505370
	virtual bool GetRandomCreationPoint(uint32_t group, const cS3DVector3 &center, float minRadius, float maxRadius, cS3DVector3 &point, uint32_t flags, cS3DVector3 *direction);   // 0x00506DC0
	virtual cISC4Automaton *Dispatch(uint32_t group, const tDispatchLocation &from, const tDispatchLocation &to, uint32_t flags, uint8_t minLength, const cGZPersistResourceKey &modelKey, uint8_t priority);   // 0x005053E0
	virtual cISC4Automaton *Dispatch(cISC4Automaton *automaton, const tDispatchLocation &from, const tDispatchLocation &to, uint32_t flags, uint8_t minLength);   // 0x005053F0
	virtual bool TranslateDispatchLocation(const tDispatchLocation &location, SC4Rect<int32_t> &cells);   // 0x00506F50
	virtual bool TranslateDispatchLocation(const tDispatchLocation &location, cS3DVector3 &position);   // 0x00507120
	virtual bool ChaseAutomaton(cISC4Automaton *param_1, cISC4Automaton *param_2);   // 0x005072E0
	virtual bool ChaseAutomaton(uint32_t group, float param_2, cISC4Automaton *param_3, bool param_4);   // 0x00511260
	virtual void SetMaxCount(int32_t count);   // 0x0050AA60
	virtual bool HandleTuningParametersChanged();   // 0x00648F00
	virtual tExemplarData *ChooseRandomExemplar(uint32_t group, int32_t layer, int32_t cellX, int32_t cellZ);   // 0x0050BE90
	virtual tExemplarData *ChooseRandomExemplarByFilter(uint32_t group, uint32_t param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5);   // 0x0050C0D0
	virtual tExemplarData *ChooseExemplarByCrimeType(uint32_t group, uint32_t crimeType, int32_t layer);   // 0x0050C1D0
	virtual std::vector<tExemplarData> &GetExemplarData();   // 0x004FBC30
	virtual void *GetExemplarDataMap();   // 0x004FBC40
	virtual bool CanCreateGroup(uint32_t id) const;   // 0x0050C300
	virtual bool TrackAutomataGroupInstances(uint32_t group, bool track);   // 0x00513C40
	virtual bool GetInstancesOfGroup(uint32_t group, void *&automatonSet) const;   // 0x00510040
	virtual void ReleaseAutomatonSet(void *automatonSet);   // 0x0050CDE0
	virtual void SetCameraFollow(cISC4Automaton *automaton);   // 0x0050A930
	virtual bool IsCameraFollowUpdating() const;   // 0x00505400
	virtual uint32_t GetSourceBuildingCount(uint32_t group) const;   // 0x0050BE30
	virtual uint32_t GetSourceBuildingCountForAutomataGroup(uint32_t group) const;   // 0x00505410

	virtual ~cSC4AutomataManager();   // 0x00512CD0   slot 38
	virtual bool StaticInit();   // 0x00513910
	virtual bool StaticShutdown();   // 0x00506600
	virtual bool IsAutomatonOnscreen(cISC4Automaton *automaton);   // 0x00507AC0
	virtual float GetClockMultiplier(int32_t layer);   // 0x0050C8B0
	virtual void PostNotificationMessage(uint32_t message, cISC4Automaton *automaton, uint32_t param_3, uint32_t param_4);   // 0x00507B80
	virtual tExemplarData *FindExemplarFromModelKey(const cGZPersistResourceKey &key);   // 0x00507B00
	virtual bool DestroyAutomata();   // 0x00511990
	virtual cISC4Automaton *CreateAutomatonInternal(uint32_t group, uint32_t flags, const cGZPersistResourceKey &modelKey, const tExemplarData *exemplar, uint8_t priority);   // 0x00510690
	virtual bool AdjustCountForAutomaton(uint8_t priority);   // 0x0050A740
	virtual bool HandleViewChanged();   // 0x00506CD0
	virtual bool HandleViewZoomChanged(int32_t oldZoom, int32_t newZoom);   // 0x00505350
	virtual bool HandleViewFilterChanged(const cSC4ViewFilterInformation *param_1, const cSC4ViewFilterInformation *param_2);   // 0x0050A5D0
	virtual bool HandleInsertNetworkOccupant(cISC4NetworkOccupant *occupant);   // 0x004FC900
	virtual bool HandleRemoveNetworkOccupant(cISC4NetworkOccupant *occupant);   // 0x004FC900
	virtual bool HandleNewBuilding(cISC4BuildingOccupant *building);   // 0x0050C6A0
	virtual bool HandleInsertOccupant(cISC4Occupant *occupant);   // 0x00506D50
	virtual bool HandleRemoveOccupant(cISC4Occupant *occupant);   // 0x0050C7E0
	virtual void HandlePostCityInit();   // 0x0050F2C0
	virtual bool HandleRemoveController(cISC4AutomataController *controller);   // 0x0050A670
	virtual bool HandleRenderPropertiesChanged();   // 0x00648F00
	virtual void HandleOccupantGroupChanged(cISC4Automaton *automaton);   // 0x0050F690
	virtual bool UpdateZoomAndRotation();   // 0x0050A520
	virtual bool AddAutomatonInternal(cISC4Automaton *automaton);   // 0x005073D0
	virtual bool RemoveAutomatonInternal(cISC4Automaton *automaton);   // 0x00507430
	virtual void DoAnimationTick(uint32_t time, float elapsed);   // 0x0050A7B0
	virtual void UpdateCameraFollow(float elapsed);   // 0x00507470
	virtual void SeedTrackedBuildingsMap();   // 0x0050F930
	virtual void ScanExemplars();   // 0x00514520
	virtual void InitExemplarData(tExemplarData &data, cISCResExemplar *exemplar);   // 0x0050F9C0

	// cIGZMessageTarget, cIGZMessageTarget2
	virtual bool DoMessage(cGZMessage &message);   // 0x0050DD30
	virtual bool DoMessage(cIGZMessage2 *message);   // 0x00506970

	// cIGZSerializable
	virtual bool Write(cIGZOStream &stream);   // 0x0050CB80, const in the Mac builds
	virtual bool Read(cIGZIStream &stream);   // 0x005108E0
	virtual uint32_t GetGZCLSID();   // 0x00512740

	bool ReadInternal(cIGZIStream &stream, uint16_t version);   // 0x0050FEB0
	static bool CalculateSimSpeedModifier();   // 0x00507BF0
	static cISC4AutomataManager *GetAutomataManagerForGroup(uint32_t group);   // 0x0050CCA0
	static cISC4Automaton *StaticCreateAutomaton(uint32_t group, const cS3DVector3 &position, uint32_t flags, const cGZPersistResourceKey &modelKey, cIGZMessageTarget2 *callback, uint8_t priority);   // 0x0050CDA0
	static void EnumAutomatonExemplar(const cGZPersistResourceKey &key, void *manager);   // 0x00513A60

	bool isLoaded;                                // +0x10, ReadInternal() sets it
	SC4Rect<float> visibleArea;                   // +0x14, HandleViewChanged()
	SC4Rect<float> previousVisibleArea;           // +0x24
	bool isInitialized;                           // +0x34, Init()
	uint32_t refCount;                            // +0x38
	int32_t maxAutomata;                          // +0x3c, SetMaxCount()
	uint32_t softMaxAutomata;                     // +0x40, a part of maxAutomata, AdjustCountForAutomaton()
	std::list<cISC4Automaton *> automata;         // +0x44
	uint32_t automataCount;                       // +0x48
	bool isActive;                                // +0x4c, IsActive()
	bool isPaused;                                // +0x4d, IsPaused()
	cRZRandomSuper random;                        // +0x50
	std::vector<tExemplarData> exemplarData;      // +0xa18, GetExemplarData()
	std::map<uint32_t, std::vector<uint32_t> > exemplarDataMap;   // +0xa24, the places in exemplarData for each group, GetExemplarDataMap()
	uint32_t field_0xa30[3];
	uint8_t minZoom;                              // +0xa3c, GetMinZoom()
	bool field_0xa3d;
	uint32_t exemplarType;                        // +0xa40, EnumAutomatonExemplar()
	uint32_t defaultGroup;                        // +0xa44
	uint32_t defaultClassID;                      // +0xa48, CreateAutomatonInternal()
	bool field_0xa4c;
	std::hash_map<uint32_t, tAutomatonSet> trackedGroups;   // +0xa50, TrackAutomataGroupInstances()
	// The program treats the counts as unsigned (0x0050C7E0). They are int32_t here because it calls 0x005E04A0 and 0x004F0940,
	// and the functions of a table with unsigned int counts are at 0x00973AC4 and 0x009978AF.
	std::hash_map<uint32_t, int32_t> sourceBuildingCounts;   // +0xa64, GetSourceBuildingCount()
	bool needsRecount;                            // +0xa78, HandlePostCityInit() counts the buildings again
	cISC4TrafficNetworkMap *trafficNetwork;       // +0xa7c, this one and the next two: Init()
	cISC4AutomataScriptSystem *scriptSystem;      // +0xa80
	cISC4AutomataControllerManager *controllerManager;   // +0xa84

private:
	struct CheckLayout;
};

struct cSC4AutomataManager::CheckLayout
{
	typedef char Location[sizeof(tDispatchLocation) == 0x14 ? 1 : -1];
	typedef char Exemplar[sizeof(tExemplarData) == 0x6c ? 1 : -1];
	typedef char AtAutomata[offsetof(cSC4AutomataManager, automata) == 0x44 ? 1 : -1];
	typedef char AtRandom[offsetof(cSC4AutomataManager, random) == 0x50 ? 1 : -1];
	typedef char AtExemplars[offsetof(cSC4AutomataManager, exemplarData) == 0xa18 ? 1 : -1];
	typedef char AtTracked[offsetof(cSC4AutomataManager, trackedGroups) == 0xa50 ? 1 : -1];
	typedef char AtCounts[offsetof(cSC4AutomataManager, sourceBuildingCounts) == 0xa64 ? 1 : -1];
	typedef char Size[sizeof(cSC4AutomataManager) == 0xa88 ? 1 : -1];
};

#endif
