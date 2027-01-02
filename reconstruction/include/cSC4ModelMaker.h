#ifndef SC4_CSC4MODELMAKER_H
#define SC4_CSC4MODELMAKER_H
// cSC4ModelMaker (class ID 0xA9C741B3): makes the 3D models of the occupants around the visible part of the city, changes them with zoom, rotation,
// view filter and state, and removes those that are no longer needed. 0x114 bytes, created by 0x004929B0, constructor 0x00491AD0, destructor 0x00491C90.
//
// A class of the original: the symbols of the Mac build have it.
//   base                       vtable
//   +0x000 cIGZMessageTarget2  0x00A8EDF8, 5 slots, the destructor (0x004929D0) is the last one
//   +0x004 cIGZSerializable    0x00A8EDE0, 6 slots
// QueryInterface (0x0048EA70) answers 1, 0x452294AA and 0xA9C741B3 with the object itself and 0xE4FDA3D4 with the second base.
//
// Names of functions are those of the Mac build, except where "our name" is written. "Likely" means that the name is from there, but that it is not
// certain that it belongs to this address. Names of members are ours: the constructor sets them at these offsets, and the comments name a function
// that shows what they hold.
#include <stddef.h>
#include <vector>
#include "gzcom.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4Occupant.h"
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cSC4OccupantFilter.h"
#include "cSTEOverlayManager.h"
#include "SC4Point.h"
#include "SC4Rect.h"

struct cGZPersistResourceKey;
class cIGZPersistResourceManager;
class cIS3DModelInstance;
class cISC43DRender;
class cISC4BuildingOccupant;
class cISC4FoundationOccupant;
class cISC4Lot;
class cISC4LotDeveloper;
class cISC4LotManager;
class cISC4NetworkOccupant;
class cISC4OccupantManager;
class cISC4PropOccupant;
class cISCPropertyHolder;
class cISTETerrain;
struct cS3DTransform;
class cSC4ModelMaker;
class cSC4ViewFilterInformation;
class SC4ViewUtilities;

// The models that stand for one occupant. 17 slots, vtable 0x00AA4468 (cSC43DPlaceableObject). Names and order: work/gx/classtables.
class cISC43DPlaceableObject : public cIGZUnknown
{
public:
	virtual uint32_t GetModelCount() = 0;   // slot 3
	virtual uint32_t GetModels(cIS3DModelInstance **models, uint32_t &count) = 0;   // 0x005EBC00 returns count, how many it has copied
	virtual bool AddModel(cIS3DModelInstance *model) = 0;
	virtual bool RemoveModel(cIS3DModelInstance *model) = 0;
	virtual bool AddOverlay(uint32_t overlayId) = 0;
	virtual void SetVisibility(bool visible) = 0;
	virtual void SetOverlaysVisible(bool visible) = 0;
	virtual bool IsVisible() const = 0;   // slot 10
	virtual void RemoveAll() = 0;
	virtual uint32_t GetZoomLevelsCreatedFor() const = 0;
	virtual void SetZoomLevelsCreatedFor(uint32_t zoomLevels) = 0;
	virtual uint32_t GetRotationsCreatedFor() const = 0;
	virtual void SetRotationsCreatedFor(uint32_t rotations) = 0;
	virtual ~cISC43DPlaceableObject() {}   // slot 16
};

// Loads the models around the visible area in a thread of its own. 0x188 bytes (0x00494DA0 allocates it), vtable 0x00A8ED5C with 4 slots, the last one
// is the destructor. Only what cSC4ModelMaker uses is declared.
class cSC4ModelBackgroundLoader : public cIGZUnknown
{
public:
	cSC4ModelBackgroundLoader();   // 0x0048E2B0
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	bool Init(cSC4ModelMaker *newModelMaker);   // 0x0048E900
	bool Shutdown();   // 0x0048CC90
	void SuspendLoading();   // 0x0048C960
	void ResumeLoading();   // 0x0048C970
	void ExpandLoadRect(SC4Rect<int32_t> &rect, int32_t zoom);   // 0x0048CA40
	void RefocusLoadToNewViewLocation(SC4Rect<int32_t> &rect, SC4Point<int32_t> &center);   // 0x0048CB40
	void CancelAllLoadTasks();   // 0x0048CD60
	void StartLoadingForZoomAndRotation(int32_t zoom, int32_t rotation, SC4Rect<int32_t> &rect, SC4Point<int32_t> &center);   // 0x0048DAE0
	void ProcessBackgroundThreadToMainThreadCommunications();   // 0x0048E170

	bool initialized;            // +0x04
	char pad_0x05[0x18 - 0x05];
	cSC4ModelMaker *modelMaker;   // +0x18, 0x0048E900
	char pad_0x1c[0x188 - 0x1c];
};

// Sends an animation tick to its targets, in the order of their priority. Names of the Mac build, class table 0x00A86760 (cSC4AnimationTickManager).
class cISC4AnimationTickManager : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool AddTickableObject(cIGZMessageTarget2 *target, uint32_t priority) = 0;   // 0x00448B70
	virtual bool RemoveTickableObject(cIGZMessageTarget2 *target, uint32_t priority) = 0;   // 0x00448C70
};
namespace SL { cISC4AnimationTickManager *ATM(); }   // 0x00602600

// Starts and stops the animation of occupants. 0x5C bytes (0x00494DA0 allocates it). Only what cSC4ModelMaker uses is declared.
class cSC4AnimationCoordinator : public cIGZMessageTarget2
{
public:
	cSC4AnimationCoordinator();   // 0x00447750
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cIGZMessage2 *pMessage);   // 0x00446EB0

	void SetOccupantAnimation(cISC4Occupant *occupant, bool enable);   // 0x00446890
	bool Shutdown();   // 0x00447900
	bool Init();   // 0x00447B20

	char pad_0x04[0x5c - 0x04];
};

// An array on the stack that takes larger ones from the heap. Name and arguments of the template from the Mac build, which has the function New for
// cIS3DModelInstance *, 10 and 1. A source that shows New expanded defines it itself.
template <class T, int kCount, int kUnknown> class cRZStackAllocator
{
public:
	cRZStackAllocator() : count(-1), heap(0) {}
	~cRZStackAllocator()
	{
		if (count != -1 && heap)
			operator delete(heap);
	}
	T *New(uint32_t newCount);   // 0x0048EE50 for the models

	int32_t count;   // -1 until New was called
	T *heap;
	T local[kCount];
};
typedef cRZStackAllocator<cIS3DModelInstance *, 10, 1> SC4ModelArray;   // our name

// called and not expanded; the program has one copy for all types
template <> void **cRZAutoRefCount<cISC4FoundationOccupant>::AsPPVoid();   // 0x004F20A0
template <> void **cRZAutoRefCount<cISC4NetworkOccupant>::AsPPVoid();   // 0x004F20A0

// Which model an occupant has.
class cSC4ModelMakerUtility
{
public:
	static uint32_t GetModelProperty1Instance(uint32_t instance, int32_t zoom, int32_t rotation);   // 0x00496590
	static bool FoundationOccupantUsesBuildingStyleModels(cISC4Occupant *occupant);   // 0x004965B0
	static bool OccupantUsesBuildingStyleModels(cISC4Occupant *occupant);   // 0x004965F0
	static void GetOccupantOrientationAndState(cISC4Occupant *occupant, uint32_t &state, int32_t &orientation);   // 0x00496670
	static uint32_t GetOccupantModelClass(cISC4Occupant *occupant);   // 0x00496950
	static void GetAllModelInstanceIDs(std::vector<unsigned long> &instances, std::vector<float> *offsets, cISC4Occupant *occupant, int32_t zoom, int32_t rotation, int32_t orientation, bool isFixed, uint32_t state, uint32_t *type, uint32_t *group);   // 0x00497120
	static uint32_t GetModelInstanceID(cISC4Occupant *occupant, int32_t zoom, int32_t rotation, int32_t orientation, bool isFixed, uint32_t *type, uint32_t *group);   // 0x00497180
};

class cSC4ModelMaker : public cIGZMessageTarget2, public cIGZSerializable
{
public:
	enum OperationType
	{
		kOperationNone,
		kOperationCreated,       // 0x00494970
		kOperationDestroyed,     // 0x00493750
		kOperationShown,         // 0x00493B90
		kOperationChanged,       // 0x00494A30
		kOperationMoved,         // 0x004937D0
		kOperationHighlighted,   // 0x00493A00
		kOperationInserted,      // 0x00494290
		kOperationRemoved        // 0x00494310
	};
	// A change of an occupant that waits for CommitDeferredOccupantOperations. Name of the Mac build, 8 bytes.
	struct DeferredOccupantOperation
	{
		DeferredOccupantOperation() {}
		explicit DeferredOccupantOperation(cISC4Occupant *newOccupant) { occupant = newOccupant; }   // not in the Mac build, the code of 0x00493B90 shows it
		DeferredOccupantOperation(cISC4Occupant *newOccupant, OperationType newType);   // 0x0048EF20

		void Clear()
		{
			type = kOperationNone;
			occupant.AsPPVoid();   // only releases the pointer
		}

		cRZAutoRefCount<cISC4Occupant> occupant;
		int8_t type;           // +0x04, an OperationType
		int8_t oldHighlight;   // +0x05, both only for kOperationHighlighted
		int8_t newHighlight;
	};

	cSC4ModelMaker();   // 0x00491AD0
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x0048EA70
	virtual uint32_t AddRef();   // 0x004664A0
	virtual uint32_t Release();   // 0x00493EC0
	virtual bool DoMessage(cIGZMessage2 *pMessage);   // 0x00495F10
	virtual bool Write(cIGZOStream &gzOut);   // 0x0048EF60
	virtual bool Read(cIGZIStream &gzIn);   // 0x0048F090
	virtual uint32_t GetGZCLSID();   // 0x0048EA60
	virtual ~cSC4ModelMaker();   // 0x00491C90

	bool Init();   // 0x00494800
	bool Shutdown();   // 0x004929F0
	void CreateOccupantFilters();   // 0x00493EF0
	void DetermineLoadRadiusAroundVisibleArea();   // 0x0048EB50, likely

	// what DoMessage passes on
	void DoPostCityInit();   // 0x00494DA0
	void DoOccupantCreated(cISC4Occupant *occupant, bool visible, uint32_t occupantType);   // 0x00494970
	void DoOccupantDestroyed(cISC4Occupant *occupant, bool visible, uint32_t occupantType);   // 0x00493750
	void DoOccupantChanged(cISC4Occupant *occupant, bool visible, uint32_t occupantType);   // 0x00494A30
	void DoOccupantMoved(cISC4Occupant *occupant, bool visible, uint32_t occupantType);   // 0x004937D0
	void DoOccupantInserted(cISC4Occupant *occupant, bool visible, uint32_t occupantType);   // 0x00494290
	void DoOccupantRemoved(cISC4Occupant *occupant, bool visible, uint32_t occupantType);   // 0x00494310, likely
	void DoOccupantShown(cISC4Occupant *occupant, bool visible, uint32_t occupantType);   // 0x00493B90
	void DoOccupantHilighted(cISC4Occupant *occupant, int32_t oldHighlight, int32_t newHighlight);   // 0x00493A00
	void DoBuildingCompletionChanged(cISC4BuildingOccupant *building);   // 0x0048FFF0
	void DoPropStateChanged(cISC4PropOccupant *prop, uint8_t state);   // 0x00494900
	void DoLotStateChanged(cISC4Lot *lot, uint32_t oldState, uint32_t newState);   // 0x00493D60, likely
	void DoZoomAndRotationChange(int32_t oldZoom, int32_t oldRotation, int32_t newZoom, int32_t newRotation);   // 0x00495B00
	void DoViewTranslationChange();   // 0x00495D90
	void DoViewFilterChange(cSC4ViewFilterInformation *oldFilter, cSC4ViewFilterInformation *newFilter);   // 0x004959C0
	void DoLightingChanged();   // 0x004930F0
	void EnableDeferredOccupantOperations(bool enable);   // 0x00495970, counts its callers
	void CommitDeferredOccupantOperations();   // 0x00494B30

	// which cells have models
	void UpdateModelLoadRect();   // 0x0048F660
	void UpdateFocusOfBackgroundLoad();   // 0x0048EAE0
	void LoadForZoomLevelCompleted(int32_t zoom);   // 0x0048EAD0
	void ComputeCityExclusionRects(const SC4Rect<int32_t> &cells, SC4Rect<int32_t> *outside);   // 0x0048ED20, our name: the four parts of the city around cells
	void UnloadUnnecessaryModels();   // 0x00492530, likely
	void RemoveModelsInappropriateForRotation(int32_t rotation);   // 0x00492780, likely
	bool OccupantFilterIterationFunction(cISC4Occupant *occupant);   // 0x00495360
	void LoadOccupantModelsForZoomAndRotation(cISC4Occupant *occupant, int32_t zoom, int32_t rotation);   // 0x00495430

	// models of one occupant
	bool AddModels(cISC4Occupant *occupant, int32_t zoom, int32_t rotation, uint32_t occupantType, bool visible);   // 0x00494390
	bool RemoveModels(cISC4Occupant *occupant, uint32_t occupantType);   // 0x00493340
	bool ChangeModels(cISC4Occupant *occupant, uint32_t occupantType, int32_t changes);   // 0x0048F290
	bool LoadModelsCommon(cISC4Occupant *occupant, int32_t zoom, int32_t rotation, uint32_t occupantType);   // 0x00490C70
	bool LoadBuildingModels(cISC4Occupant *occupant, int32_t zoom, int32_t rotation, uint32_t occupantType);   // 0x004919F0, likely; LoadFloraModels has the same code
	bool LoadFoundationModels(cISC4Occupant *occupant, int32_t zoom, int32_t rotation, uint32_t occupantType);   // 0x00491040
	bool LoadPropModels(cISC4Occupant *occupant, int32_t zoom, int32_t rotation, uint32_t occupantType);   // 0x00491A30
	bool LoadLotBaseTextureModels(cISC4Occupant *occupant, int32_t zoom, int32_t rotation, uint32_t occupantType);   // 0x0048F490
	bool LoadNetworkModels(cISC4Occupant *occupant, int32_t zoom, int32_t rotation);   // 0x0048F4D0
	bool LoadUndergroundConnectionModels(cISC4Occupant *occupant, int32_t zoom, int32_t rotation);   // 0x0048F5B0
	bool CreateOccupantShadow(cISC4Occupant *occupant, int32_t zoom, int32_t rotation);   // 0x00491230
	cIS3DModelInstance *AddModel(cISC4Occupant *occupant, const cGZPersistResourceKey &modelKey, int32_t rotation, int32_t orientation, bool isFixed, const float *position, const float *offset);   // 0x004902E0, does not use rotation
	cIS3DModelInstance *CreatePlaceHolderModelInstance(cISC4Occupant *occupant, int32_t zoom, int32_t rotation, int32_t orientation, bool isFixed);   // 0x0048F920
	void FindModelTransform(cISCPropertyHolder *properties, bool isFixed, int32_t orientation, const float *position, const float *offset, cS3DTransform *transform);   // 0x0048FA40

	int32_t GetZoomFromFlag(uint32_t zoomLevels);   // 0x0048EA00, our name: the lowest bit that is set, 5 for none
	int32_t GetRotationFromFlag(uint32_t rotations);   // 0x0048EA30, our name: the same for the four rotations, 4 for none

	// state of a lot, terrain under buildings
	bool GetOccupantLotCondition(cISC4Occupant *occupant, uint32_t &condition);   // 0x0048F200
	bool ApplyLotStateEffect(cISC4Occupant *occupant, uint32_t occupantType, uint32_t state, uint32_t oldState);   // 0x004933A0
	bool ApplyStateEffectToModels(cISC4Occupant *occupant, uint32_t occupantType, uint32_t state, uint32_t oldState);   // 0x00493C80
	void RebuildDynamicTexture(int32_t index);   // 0x00492CC0
	bool DoTerrainHidingForOccupantCells(cISC4Occupant *occupant, uint32_t occupantType, bool hide);   // 0x00492440
	bool DoTerrainHidingForCells(const SC4Rect<int32_t> &cells, bool hide);   // 0x00491CD0

	bool initialized;                          // +0x08
	bool registered;                           // +0x09, for the messages of a running city (0x00494DA0, 0x004929F0)
	bool loadedFromSavegame;                   // +0x0A, set by Read
	uint32_t refCount;                         // +0x0C
	cIGZPersistResourceManager *resourceManager;   // +0x10, 0x00494800; this and the other interface pointers are counted by hand, backgroundLoader too
	cISC43DRender *renderer;                   // +0x14, 0x00494800
	SC4ViewUtilities *viewUtilities;           // +0x18, not counted
	cISC4AnimationTickManager *tickManager;   // +0x1C, what SL::ATM (0x00602600) returns
	int32_t zoom;                              // +0x20, -1 until the city is there
	int32_t rotation;                          // +0x24
	int32_t cityWidth;                         // +0x28, in cells, like all rectangles and points here (0x00494DA0)
	int32_t cityDepth;                         // +0x2C
	SC4Rect<int32_t> cityCells;                // +0x30, all cells of the city (0x00494DA0)
	uint32_t field_0x40;                       // in the savegame, no other use is known
	bool viewChangePending;                    // +0x44, while set, DoMessage only keeps the new zoom and rotation (0x00495F10); what sets it is not known
	int32_t pendingZoom;                       // +0x48
	int32_t pendingRotation;                   // +0x4C
	bool changesManyModels;                    // +0x50, the terrain under single occupants is left alone (0x00493340)
	cISC4OccupantManager *occupantManager;     // +0x54, 0x00494DA0
	cISC4OccupantFilter *viewFilter;           // +0x58, of the view window (0x00494800)
	cSC4OccupantTypesFilterHashed *modelTypes;   // +0x5C, types of occupants that have models (0x00493EF0)
	cSC4OccupantTypesFilterHashed *terrainHidingTypes;   // +0x60, those that can hide the terrain (0x00493340)
	cSC4ZoomRotationModelChangeOccupantFilter *zoomRotationFilter;   // +0x64, 0x00493EF0
	cISC4LotManager *lotManager;               // +0x68, 0x00494DA0
	cISC4LotDeveloper *lotDeveloper;           // +0x6C, 0x00494DA0
	cISTETerrain *terrain;                     // +0x70, 0x00494DA0
	cSC4AnimationCoordinator *animationCoordinator;   // +0x74, 0x00494DA0
	int32_t loadRadius[5];                     // +0x78, for each zoom: cells around the visible area (0x0048EB50, 0x0048F660)
	SC4Rect<int32_t> modelLoadRect;            // +0x8C, 0x0048F660
	SC4Point<int32_t> viewCenter;              // +0x9C, 0x0048F660
	bool backgroundLoadActive;                 // +0xA4, LoadForZoomLevelCompleted clears it
	SC4Point<int32_t> lastLoadCenter;          // +0xA8, viewCenter when the loader was told last (0x0048EAE0)
	uint32_t allZoomLevels;                    // +0xB0, a bit for each zoom
	uint32_t allRotations;                     // +0xB4, a bit for each rotation
	bool usesBackgroundLoader;                 // +0xB8
	cSC4ModelBackgroundLoader *backgroundLoader;   // +0xBC, 0x00494DA0
	bool saving;                               // +0xC0, between the messages before and after saving (0x00495F10)
	bool ignoresMissingModelData;              // +0xC1, 0x00494DA0
	bool canUnloadModels;                      // +0xC2, set when the view changes (0x00495B00, 0x00495D90), UnloadUnnecessaryModels clears it (0x00492530)
	bool mouseScrolling;                       // +0xC3, 0x00495F10
	cS3DVector3 textureLight;                  // +0xC4, red, green and blue of the light in effectTextures (0x004930F0, 0x00492CC0)
	cRZAutoRefCount<cS3DTextureBinding> effectTextures[5];   // +0xD0, 0x00492CC0
	std::vector<DeferredOccupantOperation> deferredOperations;   // +0xE4
	int32_t deferCount;                        // +0xF0, how many callers want operations deferred (0x00495970)
	float yaw;                                 // +0xF4, of the view (0x00495B00)
	float viewAngle;                           // +0xF8
	float pitch;                               // +0xFC
	float projectedPitch;                      // +0x100
	int32_t oldZoom;                           // +0x104, all four -1 at first, 0x00495B00 keeps what it is called with
	int32_t oldRotation;
	int32_t newZoom;                           // +0x10C, also set by 0x00494DA0 and 0x00495F10
	int32_t newRotation;
};

struct cSC4ModelMakerLayout
{
	typedef char AtZoom[offsetof(cSC4ModelMaker, zoom) == 0x20 ? 1 : -1];
	typedef char AtOccupantManager[offsetof(cSC4ModelMaker, occupantManager) == 0x54 ? 1 : -1];
	typedef char AtLoadRadius[offsetof(cSC4ModelMaker, loadRadius) == 0x78 ? 1 : -1];
	typedef char AtBackgroundLoader[offsetof(cSC4ModelMaker, backgroundLoader) == 0xbc ? 1 : -1];
	typedef char AtDeferredOperations[offsetof(cSC4ModelMaker, deferredOperations) == 0xe4 ? 1 : -1];
	typedef char OperationSize[sizeof(cSC4ModelMaker::DeferredOccupantOperation) == 0x8 ? 1 : -1];
	typedef char LoaderSize[sizeof(cSC4ModelBackgroundLoader) == 0x188 ? 1 : -1];
	typedef char CoordinatorSize[sizeof(cSC4AnimationCoordinator) == 0x5c ? 1 : -1];
	typedef char Size[sizeof(cSC4ModelMaker) == 0x114 ? 1 : -1];
};

#endif
