#ifndef SC4_CSC4VEHICLE_H
#define SC4_CSC4VEHICLE_H
// cSC4Vehicle (0x2b8 bytes): an automaton that drives on the network: cars, trucks, buses and trains. The player can drive one.
// SC4000/SC4Automata/source/SC4Vehicle.cpp in the Mac builds, which give the names of the functions and of their argument types.
// Order of the virtual functions: class tables 0x00A9D488 (192 slots), 0x00A9D400, 0x00A9D3E4, 0x00A9D380, 0x00A9D368 and 0x00A9D358.
// Names of the fields are ours. They are shown by the constructor (0x005628F0), Shutdown(), Write() and Read(), and the functions named beside them.
#include <stddef.h>
#include <deque>
#include <vector>
#include "cRZAutoRefCount.h"
#include "cS3DVector2.h"
#include "cS3DVector3.h"
#include "cSC4TrafficAutomaton.h"

class cSC4VehicleManager;

// How a vehicle of an automata group behaves while the player drives it. The names of the fields are those that the function at 0x0051DC20 reads from the
// Lua table of the group (there with the spelling TurnAngleThreshhold).
struct tAutomataPlayerDriveParams
{
	int32_t minZoom;
	int32_t startingZoom;
	float maxSpeed;                               // +0x08
	float minSpeed;
	float accelPerSecond;                         // +0x10
	float decelPerSecond;
	float offRoadSpeedModifier;                   // +0x18
	float decaySpeedPerSec;
	float maxTurnAngle;                           // +0x20
	float offRoadTurnAngleRange[2];               // +0x24
	float turnPerSec;
	float restoreTurnPerSec;                      // +0x30
	float turnAngleThreshold;
	float gripPercentage;                         // +0x38
	float guardrailDotTolerance;
	float guardrailDistance;                      // +0x40
	float guardrailPercentage;
	float relativeDensity;                        // +0x48
	float trainDerailmentThrottleDuration;
	float trainFullThrottlePitchMax;              // +0x50
	float maxTapDuration;
	float tankTurnInPlace;                        // +0x58
	float hitPoints;
	// fields for aircraft follow, up to +0x94
};

class cSC4Vehicle : public cSC4TrafficAutomaton
{
public:
	cSC4Vehicle(cSC4VehicleManager *manager, cGZPersistResourceKey key);   // 0x005628F0

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x0055B660
	virtual bool Init();   // 0x0055B9B0
	virtual bool Shutdown();   // 0x005602F0
	virtual bool HandlePlayerDriveCommand(int32_t command, bool param_2);   // 0x0055B6C0
	virtual bool HandleCollision(cISC4Automaton *other, const cS3DVector3 &param_2);   // 0x0055C8C0
	virtual bool DoAnimationTick(uint32_t time, float elapsed);   // 0x0055BA20
	virtual cRZString &GetDebugExtraText() const;   // 0x00562AC0
	virtual bool DoStateTick(float elapsed);   // 0x0055CA90
	virtual bool HandleEnterState(tAutomataState *state);   // 0x0055B6D0
	virtual bool DoPlayerDriveTick(float elapsed);   // 0x005603F0
	virtual bool DoBumpedTick(float elapsed);   // 0x005DEB40, gives false
	virtual bool DoCollideTick(float elapsed);   // 0x0055B740
	virtual bool TranslatePlayerDriveCommands(tAutomataStatePlayerDrive *state, float elapsed);   // 0x0055C600
	virtual cSC4Automaton *GetCollidingAutomaton(float elapsed);   // 0x005573C0
	virtual void RecalculateLeaders();   // 0x0055BE70
	virtual float GetSpeedModifier() const;   // 0x0055DF50
	virtual bool DoPathTick(float elapsed);   // 0x0055CAF0
	virtual bool StartTrip(cISC4NetworkOccupant *occupant, uint32_t key, bool keepPosition);   // 0x0055D210
	virtual void SetPath(cISC4NetworkOccupant *occupant, uint32_t key, const cISC4PathInfo::tPathPoints *points, bool keepPosition);   // 0x0055D5A0
	virtual void HandleNetworkOccupantRemoved();   // 0x0055BE90
	virtual const cS3DVector3 &GetPathPos() const;   // 0x00504FF0
	virtual float GetSafeDistance();   // 0x0055D9D0
	virtual void RecalculatePathOffset();   // 0x0055B690
	virtual cSC4TrafficAutomataManager *GetTrafficAutomataManager();   // 0x0055BF60

	virtual void ShowHeadlights(bool show, bool delayed);   // 0x0055DBE0   slot 176
	virtual bool ShowMotionBlur(bool show);   // 0x0055DD10
	virtual void SetPathPos(const cS3DVector3 &newPosition);   // 0x00505110
	virtual const cS3DVector3 &GetPrevOrient() const;   // 0x00505000
	virtual void SetPrevOrient(const cS3DVector3 &orientation);   // 0x00505140   slot 180
	virtual void SavePathHistory(std::deque<tPathNode> &history, uint8_t maxCount);   // 0x00561910
	virtual bool FindBackPosition(const cS3DVector3 &front, cS3DVector3 &back, float distance, const std::deque<tPathNode> &history);   // 0x0055FE60
	virtual const std::deque<tPathNode> &GetPathHistory() const;   // 0x00505010
	virtual bool SkipTown();   // 0x0055B750
	virtual bool DoPlummetTick(float elapsed);   // 0x0055E1F0
	virtual bool DoPullOverTick(float elapsed);   // 0x0055E550
	virtual bool DoPlayerDriveOffRoadTick(float elapsed, tAutomataStatePlayerDrive *state, float distance, tAutomataPlayerDriveParams *params, cISC4NetworkOccupant *occupant);   // 0x0055ED10
	virtual void RestrictPlayerDrivePosition(const cS3DVector3 &from, cS3DVector3 &to);   // 0x0055C480
	virtual bool GetPlayerDriveLotIntersection(const cS3DVector3 &from, cS3DVector3 &to, cS3DVector2 *param_3, cS3DVector2 *param_4);   // 0x00561D20
	virtual uint8_t DoCollisionCheck(cS3DVector3 &param_1, float &param_2);   // 0x005620E0   slot 190
	virtual void UpdateMotionBlur(float elapsed);   // 0x0055DD50

	// cSC4Occupant
	virtual bool Write(cIGZOStream &stream);   // 0x0055F640
	virtual bool Read(cIGZIStream &stream);   // 0x0055BCF0

	virtual ~cSC4Vehicle();

	void ClearMotionBlur();   // 0x0055BE00
	cISC4NetworkOccupant *PlayerDriveGetNetwork(tAutomataStatePlayerDrive *state, bool &param_2, const cS3DVector3 &point, cS3DVector3 *param_4);   // 0x0055C030
	uint8_t LineIntersectsSphere(const cS3DVector3 &from, const cS3DVector3 &to, const cS3DVector3 &center, float sphereRadius, cS3DVector3 &first, cS3DVector3 &second) const;   // 0x0055BB10, number of crossings, 0 to 2
	void Check2DIntersection(float x1, float z1, float x2, float z2, const cS3DVector3 &center, float circleRadius, cS3DVector3 &point, float &distance);   // 0x0055C350
	bool FindPathIntersection(const cS3DVector3 &from, const cS3DVector3 &to, const cS3DVector3 &center, float circleRadius, cS3DVector3 &point, float minCosine);   // 0x0055CFD0
	float PlayerDriveUpdateSpeed(tAutomataStatePlayerDrive *state, tAutomataPlayerDriveParams *params, bool param_3, bool onRoad, float elapsed);   // 0x0055EA20
	void UpdateAfterDamage(tAutomataStatePlayerDrive *state, tAutomataPlayerDriveParams *params);   // 0x0055F3F0
	void ResolveCollision(cS3DVector3 param_1, float param_2, tAutomataStatePlayerDrive *state, tAutomataPlayerDriveParams *params);   // 0x0055F7B0
	bool ChooseNewPlayerDriveDestination(const cS3DVector3 &target);   // 0x0055F930

	float headlightDelay;                         // +0x254, positive: turn them on after this time, negative: off, ShowHeadlights(), DoAnimationTick()
	cRZAutoRefCount<cIS3DModelInstanceAnimated> headlights[2];   // +0x258, ShowHeadlights()
	float pathDistance;                           // +0x260, rest that InterpolateAlongPath() could not go
	cS3DVector3 pathPosition;                     // +0x264, GetPathPos(); the front end
	cS3DVector3 previousOrientation;              // +0x270, GetPrevOrient()
	std::deque<tPathNode> pathHistory;            // +0x27c, GetPathHistory()
	cIS3DModelInstanceAnimated *motionBlurModels[4];   // +0x2a4, counted, ClearMotionBlur()
	uint8_t motionBlurIndex;                      // +0x2b4, the model to move next, UpdateMotionBlur()

private:
	struct CheckLayout;
};

struct cSC4Vehicle::CheckLayout
{
	typedef char Params[sizeof(tAutomataPlayerDriveParams) == 0x60 ? 1 : -1];
	typedef char Node[sizeof(tPathNode) == 8 ? 1 : -1];
	typedef char AtDelay[offsetof(cSC4Vehicle, headlightDelay) == 0x254 ? 1 : -1];
	typedef char AtPosition[offsetof(cSC4Vehicle, pathPosition) == 0x264 ? 1 : -1];
	typedef char AtHistory[offsetof(cSC4Vehicle, pathHistory) == 0x27c ? 1 : -1];
	typedef char AtModels[offsetof(cSC4Vehicle, motionBlurModels) == 0x2a4 ? 1 : -1];
	typedef char Size[sizeof(cSC4Vehicle) == 0x2b8 ? 1 : -1];
};

#endif
