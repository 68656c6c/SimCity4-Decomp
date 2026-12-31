// cSC4CitySituationManager::SetTarget: moves the arrow, the area effect and the callbacks from the old target to the new one.
// __forceinline below is codegen-only: each mark was removed alone in this final source and the match was lost (the binary expands all of them).
#include <math.h>
#include "cIGZFramework.h"
#include "cIGZMessageTarget2.h"
#include "cISC4Automaton.h"
#include "gzcom.h"
#pragma intrinsic(sqrt, sin, cos)
#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cS3DTransform.h"
#include "cISC4VisualEffect.h"
#include "cISC4EffectsManager.h"

template <class T> struct cRZAutoRefCount {
	T *object;
	cRZAutoRefCount() : object(0) {}
	~cRZAutoRefCount() { if (object) object->Release(); }
	void Clear() { if (object) { T *old = object; object = 0; old->Release(); } }
	T **AsPP() { Clear(); return &object; }
	cRZAutoRefCount &operator=(T *other)
	{
		if (other != object) {
			T *old = object;
			if (other) other->AddRef();
			object = other;
			if (old) old->Release();
		}
		return *this;
	}
	T *operator->() const { return object; }
	operator T *() const { return object; }
};

extern float gZeroF_00528580;                  // 0xB227E0
extern float gOne_00528580;                    // 0xB09B00, 1.0f
// rows, columns and RotateY as in the matched 0046B8F0; cosine and sine as in the matched 005AE6E0 and 005989D0
namespace nS3D { void AlignZToDirWithYUp(const cS3DVector3 &direction, cS3DMatrix3 &rotation); }   // 0x80B830

struct tRect_00528580 { int left, top, right, bottom; };

cIGZFramework *RZGetFramework();                         // 0x8793EC
struct ServiceHold_00528580 {
	void *service;
	ServiceHold_00528580() : service(0) {}
	~ServiceHold_00528580();                                        // 0x424E70
};
struct GridCells_00528580 : cIGZUnknown { char pad_0x04[8]; tRect_00528580 *cells; };   // cells at +0x0c
template <> cRZAutoRefCount<GridCells_00528580> &cRZAutoRefCount<GridCells_00528580>::operator=(GridCells_00528580 *other);   // a call in the binary, 0x5447B0
struct cISC4LandfillDeveloper_00528580 {
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual GridCells_00528580 *vfn_0x30(int cellX, int cellZ);      // +0x30, name not known
};
struct cISC4Lot_00528580 {
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
	virtual void GetBoundingRect(tRect_00528580 *out);              // +0x38
};
struct cISC4LotManager_00528580 {
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
	virtual cISC4Lot_00528580 *GetOccupantLot(cISC4Occupant *occupant);   // +0x38
};
struct cSC4DispatchVehicleView_00528580 {
	bool UntrackOccupant(int id, bool force);                // 0x46EFB0
	int TrackOccupant(cISC4Occupant *occupant, int kind, int a, int b);   // 0x46F240
	void FlashIndicator(int id, bool on, float seconds);   // 0x46BF00
};
struct InsertResult_00528580 { void *node; void *table; bool inserted; };
struct OccupantSet_00528580 { InsertResult_00528580 insert(const cRZAutoRefCount<cISC4Occupant> &occupant); };   // 0x5278A0
bool RemoveOccupantListener_00528580(cISC4Occupant *occupant, void *server);   // 0x58DF10
int AddOccupantListener_00528580(cISC4Occupant *occupant, const char *name, void *listener, int a, int b, void *server);   // 0x68C180
void SetEffectRect_00528580(cISC4VisualEffect *effect, const tRect_00528580 *cells);   // 0x43FB60

extern cISC4EffectsManager *gEffectsManager_00528580;      // 0xB43D1C
extern cISC4LandfillDeveloper_00528580 *gLandfillDeveloper_00528580;              // 0xB43D28
extern cISC4City *gCity_00528580;                // 0xB43CEC
extern cISC4LotManager_00528580 *gLotManager_00528580;          // 0xB43D08
extern const char *gArrowEffectName_00528580;              // 0xB09AF8
extern const char *gAreaEffectName_00528580;               // 0xB09AF0
extern const char gListenerName_00528580[];            // 0xA80BF0

struct cSituationBase_00528580 { virtual void vfn_0x00(); };
struct cSC4CitySituationManager_00528580 : cSituationBase_00528580, cIGZMessageTarget2 {
	char pad_0x008[0xa2c - 0x008];
	cSC4DispatchVehicleView_00528580 *view;                       // +0xa2c
	int indicatorId;                          // +0xa30
	char pad_0xa34[0xa4c - 0xa34];
	cISC4Automaton *activeAutomaton;          // +0xa4c
	cRZAutoRefCount<cISC4Occupant> target;    // +0xa50
	cRZAutoRefCount<cISC4VisualEffect> areaEffect;   // +0xa54
	cRZAutoRefCount<GridCells_00528580> targetCells;                 // +0xa58
	char pad_0xa5c[0xa68 - 0xa5c];
	OccupantSet_00528580 pastTargets;                  // +0xa68
	char pad_0xa69[0xa8c - 0xa69];
	int elapsed;                              // +0xa8c
	char pad_0xa90[4];
	float timeLimit;                          // +0xa94
	char pad_0xa98[0xaa4 - 0xa98];
	cRZAutoRefCount<cISC4VisualEffect> arrowEffect;   // +0xaa4
	float GetTimeLimitSecondsFromScript();                     // 0x526EF0
	void SetTarget(cISC4Occupant *newTarget);
	__forceinline bool GetTargetArea(tRect_00528580 &area)
	{
		if (targetCells) {
			tRect_00528580 *cells = targetCells->cells;
			if (!cells)
				return false;
			area = *cells;
		} else {
			if (!gLotManager_00528580)
				return false;
			cISC4Lot_00528580 *lot = gLotManager_00528580->GetOccupantLot(target);
			if (!lot)
				return false;
			lot->GetBoundingRect(&area);
		}
		return true;
	}
};
inline cISC4Automaton *AsAutomaton_00528580(cISC4Occupant *occupant)
{
	cISC4Automaton *automaton = 0;
	if (occupant && occupant->QueryInterface(0xa9b40f05, (void **)&automaton))
		automaton->Release();
	return automaton;
}
#pragma code_seg(".text$00528580")
void cSC4CitySituationManager_00528580::SetTarget(cISC4Occupant *newTarget)
{
	if (newTarget == target)
		return;
	cISC4EffectsManager *effects = gEffectsManager_00528580;
	cRZAutoRefCount<cISC4Automaton> automaton;
	if (target) {
		if (view)
			view->UntrackOccupant(indicatorId, true);
		automaton = AsAutomaton_00528580(target);
		if (automaton) {
			automaton->RemoveCallback(this);
		} else {
			ServiceHold_00528580 server;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0xebe0e860, 0xe898ed03, &server.service);
			RemoveOccupantListener_00528580(target, server.service);
		}
	}
	if (areaEffect) {
		areaEffect->Stop(0);
		areaEffect.Clear();
	}
	if (arrowEffect) {
		arrowEffect->Stop(0);
		arrowEffect.Clear();
	}
	automaton.Clear();
	target = newTarget;
	indicatorId = 0;
	targetCells.Clear();
	if (target) {
		if (view) {
			indicatorId = view->TrackOccupant(target, 5, 0, 0);
			view->FlashIndicator(indicatorId, true, 1.0f);
		}
		if (effects && effects->CreateVisualEffect(gArrowEffectName_00528580, arrowEffect.AsPP())) {
			cS3DVector3 position(gZeroF_00528580);
			cS3DVector3 targetPosition(gZeroF_00528580);
			target->GetPosition(&targetPosition);
			if (activeAutomaton) {
				activeAutomaton->GetPosition(position);
				cS3DVector3 direction = targetPosition - position;
				float length = direction.Length();
				if (length > 0.001f) {
					direction *= gOne_00528580 / length;
					cS3DMatrix3 rotation(gZeroF_00528580);
					nS3D::AlignZToDirWithYUp(direction, rotation);
					cS3DTransform transform(gZeroF_00528580);
					transform.SetRotation(rotation);
					transform.RotateY(4.712389f);
					position.y += 10.0f;
					transform.SetPosition(position);
					arrowEffect->SetSourceTransform(transform);
					arrowEffect->Start(0);
				}
			}
		}
		automaton = AsAutomaton_00528580(target);
		if (automaton) {
			automaton->SetAutomataFlag(0x4000, true);
			automaton->AddCallback(this);
			automaton->RegisterInGameDataRegistry();
		} else {
			ServiceHold_00528580 server;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0xebe0e860, 0xe898ed03, &server.service);
			AddOccupantListener_00528580(target, gListenerName_00528580, this, 0, 0, server.service);
		}
		if (target->IsOccupantGroup(0x1406)) {
			cISC4LandfillDeveloper_00528580 *landfillDeveloper = gLandfillDeveloper_00528580;
			if (landfillDeveloper) {
				cS3DVector3 position(gZeroF_00528580);
				target->GetPosition(&position);
				int cellX, cellZ;
				gCity_00528580->PositionToCell(position.x, position.z, cellX, cellZ);
				targetCells = landfillDeveloper->vfn_0x30(cellX, cellZ);
			}
		}
		tRect_00528580 area;
		if (GetTargetArea(area) && effects) {
			if (effects->CreateVisualEffect(gAreaEffectName_00528580, areaEffect.AsPP())) {
				tRect_00528580 cells = { area.left, area.top, area.right + 1, area.bottom + 1 };
				SetEffectRect_00528580(areaEffect, &cells);
				areaEffect->Start(1);
			}
		}
		timeLimit = GetTimeLimitSecondsFromScript();
		elapsed = 0;
		pastTargets.insert(target);
	}
}
#pragma code_seg()
