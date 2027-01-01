#ifndef SC4_CSC4CITYSITUATIONMANAGER_H
#define SC4_CSC4CITYSITUATIONMANAGER_H

// cSC4CitySituationManager: the missions that the player drives (0xb00 bytes). Names are those of the Mac build or of
// the interface headers unless marked.
// Order of the virtual functions: class table 0x00A97E58 (40 slots), then 0x00A97E44 (cIGZMessageTarget2), 0x00A97E34 (cIGZMessageTarget), 0x00A97E1C (cIGZSerializable) and
// 0x00A97E08 (cIGZWinProc). Names of the fields are ours. They are shown by the constructor (0x00529FD0), Shutdown() (0x00527AC0) and the functions named
// beside them.
#include <hash_map>
#include <hash_set>
#include <list>
#include <vector>
#include <stddef.h>
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cIGZMessageTarget.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cIGZWinProc.h"
#include "cISC4Automaton.h"
#include "cISC4CitySituationAdvice.h"
#include "cISC4CitySituationManager.h"
#include "cISC4Occupant.h"
#include "cISC4VisualEffect.h"
#include "cISCLua.h"
#include "cRZAutoRefCount.h"
#include "cRZDate.h"
#include "cRZRandom.h"
#include "SC4Point.h"
#include "SC4Rect.h"

class cIGZCommandParameterSet;
class cISC4AutomataManager;
class cISC4GameDataRegistry;
class cISC4LotManager;
class cS3DVector3;
class cSC4DispatchVehicleView;

// The set of cells below needs it.
inline bool operator==(const SC4Point<uint16_t> &a, const SC4Point<uint16_t> &b) { return a.x == b.x && a.y == b.y; }

class cSC4CitySituationManager : public cISC4CitySituationManager, public cIGZMessageTarget2, public cIGZMessageTarget, public cIGZSerializable, public cIGZWinProc
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x005246B0
	virtual uint32_t AddRef();   // 0x00524750
	virtual uint32_t Release();   // 0x00525520

	// cISC4CitySituationManager
	virtual bool Init();   // 0x0052DC40
	virtual bool Shutdown();   // 0x00527AC0
	virtual uint32_t GetMissionSuccessCount(uint32_t guid) const;   // 0x00526320
	virtual cISC4CitySituationAdvice *GetActiveSituation() const;   // 0x00527620
	virtual uint32_t GetCurrentStatus() const;   // 0x005274F0
	virtual cISC4Automaton *GetActiveAuto();   // 0x00527630
	virtual cISC4Occupant *GetCurrentTarget() const;   // 0x00527640
	virtual uint32_t GetCurrentTargetIndex() const;   // 0x00527510
	virtual uint32_t GetNumTargets() const;   // 0x00527520
	virtual uint32_t GetNumTargetsRemaining() const;   // 0x00527530
	virtual float GetCurrentTimeLimitSeconds() const;   // 0x00527550
	virtual float GetCurrentSituationTime() const;   // 0x00527560
	virtual float GetCurrentTimeRemainingSeconds() const;   // 0x00527570
	virtual cRZString GetCurrentTargetName() const;   // 0x005290F0
	virtual bool GetSituationAura(float &radius, float &magnitude);   // 0x00524B70
	virtual bool GetSituationMoney(int64_t &value);   // 0x00524BB0
	virtual bool IsSituationAvailable(cISC4Occupant *occupant) const;   // 0x00525BC0
	virtual bool IsSituationAvailable(uint32_t guid) const;   // 0x00525CB0
	virtual bool InitiateSituationByGuid(uint32_t guid, bool forOccupant, uint32_t automataGroup);   // 0x0052A8B0
	virtual bool InitiateSituationForOccupant(cISC4Occupant *occupant, cISC4CitySituationAdvice *situation);   // 0x00525DC0
	virtual bool InitiateSituationByAutomataGroup(uint32_t automataGroup, bool forOccupant, bool createAutomaton);   // 0x0052AB00
	virtual void StartJoyride(cISC4Automaton *automaton, bool unknown2, cIGZMessageTarget2 *unknown3);   // 0x00524E20
	virtual void TreatAutomatonAsGroup(cISC4Automaton *automaton, uint32_t occupantGroup);   // 0x0052A7A0
	virtual void SetMaxCSI(uint8_t value);   // 0x00524BF0
	virtual uint8_t GetMaxCSI() const;   // 0x005245C0
	virtual uint32_t GetTrackedAutomataCount();   // 0x00527690
	virtual void SetCSIVisible(bool visible);   // 0x00524C20
	virtual bool GetCSIVisible() const;   // 0x00527500
	virtual bool HandleTuningParametersChanged();   // 0x005245D0
	virtual bool CountdownIsInProgress() const;   // 0x00527580
	virtual void ResetTutorials();   // 0x005266E0

	virtual ~cSC4CitySituationManager();   // 0x00527320
	virtual bool InitiatePlayerDriveMode(bool unknown1);   // 0x005252D0
	virtual bool InitiateSituation(cISC4CitySituationAdvice *situation, cISC4Automaton *automaton, bool unknown3);   // 0x0052E750
	virtual void ActivateSituation();   // 0x005276A0
	virtual void DeactivateSituation();   // 0x005294C0
	virtual void EndSituation();   // 0x00529ED0

	// cIGZMessageTarget2
	virtual bool DoMessage(cIGZMessage2 *message);   // 0x0052EB80

	// cIGZMessageTarget
	virtual bool DoMessage(cGZMessage &message);   // 0x005DEB40

	// cIGZSerializable
	virtual bool Write(cIGZOStream &stream);   // 0x00527040
	virtual bool Read(cIGZIStream &stream);   // 0x00529010
	virtual uint32_t GetGZCLSID();   // 0x005274E0

	// cIGZWinProc
	virtual bool DoWinProcMessage(cIGZWin *window, cGZMessage &message);   // 0x0052CAB0
	virtual bool DoWinMsg(cIGZWin *window, uint32_t message, uint32_t data1, uint32_t data2, uint32_t data3);   // 0x0041D4C0, returns false

	struct tSituationTrack                              // 0xc bytes, 0x0052A380
	{
		tSituationTrack() {}
		tSituationTrack(cISC4CitySituationAdvice *newSituation);   // 0x00524A00
		bool operator<(const tSituationTrack &other) const;   // 0x00524A50
		bool operator==(const tSituationTrack &other) const { return situation == other.situation; }

		cRZAutoRefCount<cISC4CitySituationAdvice> situation;
		cRZAutoRefCount<cISC4Automaton> automaton;
		uint32_t indicator;                             // +0x08, of the vehicle view, 0x00528ED0
	};
	struct hash_tCellPoint
	{
		size_t operator()(const SC4Point<uint16_t> &cell) const { return (cell.y << 16) | cell.x; }
	};
	struct tPointerHash                                 // on the Mac cISC4AutomataManager::tAutomatonPtrHash for automata
	{
		size_t operator()(const void *object) const { return reinterpret_cast<size_t>(object); }
	};
	struct tTargetCells : public cIGZUnknown            // our name; 0x00526A20, 0x00528580
	{
		char pad_0x04[8];
		SC4Rect<int32_t> *area;                         // +0x0c
	};
	typedef std::hash_set<cISC4Automaton *, tPointerHash> tAutomatonSet;
	typedef std::hash_set<SC4Point<uint16_t>, hash_tCellPoint> tCellSet;
	typedef std::hash_map<SC4Point<uint16_t>, cRZAutoRefCount<cISC4VisualEffect>, hash_tCellPoint> tCellEffectMap;

	// Some of the other functions. Names and arguments of the Mac build; those marked "our name" are not known from it.
	bool CanPlayerDrive(cISC4Automaton *automaton) const;   // 0x005245F0
	float GetFlashPeriod(float distance);   // 0x00524660, our name
	static bool sGetSuccessCount(void *key, cIGZCommandParameterSet *input, cIGZCommandParameterSet *output, cISC4GameDataRegistry *registry);   // 0x00524760, our name
	void HandleStatusChanged(int32_t newStatus);   // 0x00524C40, on the Mac with the enum cISC4CitySituationManager::eSuccessResult
	void PostMessageToSelf(uint32_t message, cISC4CitySituationAdvice *situation, cISC4Automaton *automaton);   // 0x00524D10
	void SendSituationMessage(uint32_t message, cISC4CitySituationAdvice *situation, uint32_t value);   // 0x00524D80
	cISC4Occupant *CallTargetScriptFunction(int32_t function, const std::vector<uint32_t> &groups);   // 0x00524F00
	void SetActiveAutomaton(cISC4Automaton *automaton);   // 0x00525070
	cISC4Automaton *GetTargetAsAutomaton() const;   // 0x00525100
	void UpdatePursuit(float elapsed);   // 0x00525130
	void EndDialog(cIGZWin *dialog);   // 0x00525330
	void CallScriptFunction(int32_t table, int32_t function);   // 0x00525430
	void InitScriptFuncRef(const char *name, int32_t table, int32_t &function);   // 0x005254D0
	bool GetInstancesOfGroup(const std::vector<uint32_t> &groups, tAutomatonSet &automata);   // 0x00525640
	bool GetActivePosition(cS3DVector3 &position);   // 0x005256E0
	void InitScriptRefs(cISC4CitySituationAdvice *situation);   // 0x00525800
	cISC4Occupant *ChooseRandomOccupant(std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > &occupants);   // 0x00526380
	void HandleSituationFailure(cISC4CitySituationAdvice *situation);   // 0x00526720
	float GetDistanceToTarget(bool useOccupantPosition);   // 0x00526A20
	float GetTimeLimitSecondsFromScript();   // 0x00526EF0
	void WalkCoverageNetwork(SC4Point<uint16_t> cell, uint8_t direction, uint32_t network, uint32_t &cellsLeft);   // 0x00527D30
	cISC4Occupant *FindOccupantByGroup(uint32_t group);   // 0x00528360
	void SetTarget(cISC4Occupant *target);   // 0x00528580
	int32_t CheckEscapeCitySuccess(float elapsed);   // 0x00528C70
	void TrackAutomaton(cISC4Automaton *automaton, uint32_t &indicator, bool track);   // 0x00528ED0
	void HandleInsertAutomaton(cISC4Automaton *automaton);   // 0x005291C0
	cISC4Automaton *CreateAutomatonForPlayerDrive(const std::vector<uint32_t> &groups);   // 0x005292F0
	void UpdateCoverageTarget();   // 0x00529560
	void InitNetworkCoverageCells();   // 0x00529680
	void InitLotCoverageCells();   // 0x005299C0
	void GetCurrentTargetGroups(std::vector<uint32_t> &groups);   // 0x00529AF0
	int32_t CheckCellCoverageSuccess(float elapsed);   // 0x00529B80
	cRZAutoRefCount<cISC4Automaton> FindAutomatonForSituation(cISC4CitySituationAdvice *situation);   // 0x0052A1E0
	void HandleSituationTriggered(cISC4CitySituationAdvice *situation);   // 0x0052A380
	void HandleSituationUntriggered(cISC4CitySituationAdvice *situation);   // 0x0052A650
	void HandleInsertOccupant(cISC4Occupant *occupant);   // 0x0052A7D0
	void HandleRemoveAutomaton(cISC4Automaton *automaton);   // 0x0052A830
	cISC4Occupant *FindTarget(bool notify);   // 0x0052AD00
	cISC4Occupant *CreateTarget(bool makeCurrent);   // 0x0052B200
	void InitZoneCoverageCells();   // 0x0052B450
	bool ChooseNextTarget();   // 0x0052BBC0
	void HandleAutomatonDisabled(cISC4Automaton *automaton);   // 0x0052C020
	void HandleSituationSuccess(cISC4CitySituationAdvice *situation);   // 0x0052C190
	bool InitCoverageCells();   // 0x0052C4E0
	int32_t CheckForSuccess(float elapsed);   // 0x0052C8F0
	void SetupDialog(cIGZWin *dialog, cISC4CitySituationAdvice *situation, cISC4Automaton *automaton);   // 0x0052CC50
	bool DoAnimationTick(float elapsed);   // 0x0052E300
	void HandleRemoveOccupant(cISC4Occupant *occupant);   // 0x0052E670
	void HandleAutomatonMoved(cISC4Automaton *automaton);   // 0x0052E710
	void ShowSituationPopup(cISC4CitySituationAdvice *situation, cISC4Automaton *automaton);   // 0x0052E910

	bool isInitialized;                                 // +0x14
	int32_t refCount;                                   // +0x18, AddRef()
	cRZDate field_0x1c;
	cRZAutoRefCount<cISCLua> lua;                       // +0x24, 0x00525800
	cRZRandomSuper random;                              // +0x28, 0x00529680
	bool isCSIVisible;                                  // +0x9f0, GetCSIVisible()
	bool field_0x9f1;
	cRZAutoRefCount<cISC4CitySituationAdvice> activeSituation;   // +0x9f4, GetActiveSituation()
	std::vector<cISC4AutomataManager *> automataManagers;   // +0x9f8, 0x0052A8B0
	std::list<tSituationTrack> situations;              // +0xa04, 0x0052A380
	tAutomatonSet trackedAutomata;                      // +0xa08, 0x00528ED0
	cRZAutoRefCount<cIGZUnknown> imageProc;             // +0xa1c, 0x0052CC50
	cRZAutoRefCount<cISC4LotManager> lotManager;        // +0xa20, 0x00526A20
	cIGZUnknown *field_0xa24;
	int32_t field_0xa28;
	cSC4DispatchVehicleView *vehicleView;               // +0xa2c, 0x00528ED0
	uint32_t targetIndicator;                           // +0xa30, of the vehicle view, 0x00528580
	std::hash_map<uint32_t, int16_t> successCounts;     // +0xa34, 0x0052C190
	int32_t currentStatus;                              // +0xa48, GetCurrentStatus()
	cRZAutoRefCount<cISC4Automaton> activeAutomaton;    // +0xa4c, GetActiveAuto()
	cRZAutoRefCount<cISC4Occupant> target;              // +0xa50, GetCurrentTarget()
	cRZAutoRefCount<cISC4VisualEffect> areaEffect;      // +0xa54, 0x00528580
	cRZAutoRefCount<tTargetCells> targetCells;          // +0xa58, 0x00528580
	uint32_t targetCount;                               // +0xa5c, GetNumTargets()
	uint32_t currentTargetIndex;                        // +0xa60, GetCurrentTargetIndex()
	bool hasTarget;                                     // +0xa64, 0x0052B200
	std::hash_set<cRZAutoRefCount<cISC4Occupant>, tPointerHash> pastTargets;   // +0xa68, 0x0052AD00
	float timeAtTarget;                                 // +0xa7c, milliseconds, 0x0052BC50
	float evadeTime;                                    // +0xa80, 0x0052BD30
	float pursuitTime;                                  // +0xa84, 0x00525130
	float field_0xa88;
	float currentTime;                                  // +0xa8c, GetCurrentSituationTime()
	float countdown;                                    // +0xa90, CountdownIsInProgress()
	float timeLimit;                                    // +0xa94, GetCurrentTimeLimitSeconds()
	bool field_0xa98, field_0xa99;
	cRZAutoRefCount<cIGZUnknown> field_0xa9c;
	cRZAutoRefCount<cISC4VisualEffect> field_0xaa0;     // 0x00529ED0
	cRZAutoRefCount<cISC4VisualEffect> arrowEffect;     // +0xaa4, 0x00528580
	tCellSet coverageCells;                             // +0xaa8, 0x0052C4E0
	uint32_t coveredCellCount;                          // +0xabc, 0x00529B80
	uint32_t coverageCellCount;                         // +0xac0, 0x0052C4E0
	tCellEffectMap cellEffects;                         // +0xac4, 0x00529B80
	SC4Point<uint16_t> coverageCenter;                  // +0xad8, 0x0052C4E0
	int32_t scriptFunctions[7];                         // +0xadc, -2 without a script, 0x00525800
	cRZAutoRefCount<cIGZUnknown> field_0xaf8;           // 0x00528360, 0x0052CC50
	cIGZUnknown *field_0xafc;

private:
	struct CheckLayout;
};

struct cSC4CitySituationManager::CheckLayout
{
	typedef char AtIsInitialized[offsetof(cSC4CitySituationManager, isInitialized) == 0x14 ? 1 : -1];
	typedef char AtLua[offsetof(cSC4CitySituationManager, lua) == 0x24 ? 1 : -1];
	typedef char AtIsCSIVisible[offsetof(cSC4CitySituationManager, isCSIVisible) == 0x9f0 ? 1 : -1];
	typedef char AtActiveSituation[offsetof(cSC4CitySituationManager, activeSituation) == 0x9f4 ? 1 : -1];
	typedef char AtSituations[offsetof(cSC4CitySituationManager, situations) == 0xa04 ? 1 : -1];
	typedef char AtTrackedAutomata[offsetof(cSC4CitySituationManager, trackedAutomata) == 0xa08 ? 1 : -1];
	typedef char AtImageProc[offsetof(cSC4CitySituationManager, imageProc) == 0xa1c ? 1 : -1];
	typedef char AtSuccessCounts[offsetof(cSC4CitySituationManager, successCounts) == 0xa34 ? 1 : -1];
	typedef char AtCurrentStatus[offsetof(cSC4CitySituationManager, currentStatus) == 0xa48 ? 1 : -1];
	typedef char AtTargetCount[offsetof(cSC4CitySituationManager, targetCount) == 0xa5c ? 1 : -1];
	typedef char AtPastTargets[offsetof(cSC4CitySituationManager, pastTargets) == 0xa68 ? 1 : -1];
	typedef char AtTimeLimit[offsetof(cSC4CitySituationManager, timeLimit) == 0xa94 ? 1 : -1];
	typedef char AtCoverageCells[offsetof(cSC4CitySituationManager, coverageCells) == 0xaa8 ? 1 : -1];
	typedef char AtCellEffects[offsetof(cSC4CitySituationManager, cellEffects) == 0xac4 ? 1 : -1];
	typedef char AtScriptFunctions[offsetof(cSC4CitySituationManager, scriptFunctions) == 0xadc ? 1 : -1];
	typedef char Size[sizeof(cSC4CitySituationManager) == 0xb00 ? 1 : -1];
};

#endif
