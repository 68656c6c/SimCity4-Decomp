#ifndef SC4_CSC4WATERCRAFT_H
#define SC4_CSC4WATERCRAFT_H
// cSC4Watercraft (0xdc8 bytes): ships and boats, ferries among them, those that the city sends and those that the player steers.
// SC4000/SC4Automata/source/SC4Watercraft.cpp in the Mac builds, which give the names of the functions and of FerryStationInformation.
// Order of the virtual functions: class tables 0x00A9DBB8 (129 slots), 0x00A9DB30, 0x00A9DB14, 0x00A9DAB0, 0x00A9DA9C and 0x00A9DA8C.
// Names of the fields are ours. They are shown by the constructor (0x0056D9A0), Init() (0x0056DE40) and the functions named beside them.
#include <stddef.h>
#include <vector>
#include "cISC4Lot.h"
#include "cISC4VisualEffect.h"
#include "cRZAutoRefCount.h"
#include "cRZRandom.h"
#include "cS3DVector3.h"
#include "cSC4Automaton.h"
#include "cSC4CompressedRouteReader.h"

struct cS3DTransform;

// The way of a ferry from one of its two stations (0x34 bytes).
struct FerryStationInformation
{
	FerryStationInformation() {}
	FerryStationInformation(const FerryStationInformation &other);   // 0x0056D8B0
	FerryStationInformation &operator=(const FerryStationInformation &other);   // 0x0056D920

	cRZAutoRefCount<cISC4Lot> station;            // +0x00, where the way starts, none for a way that comes from outside the city
	std::vector<uint8_t> route;                   // +0x04, packed, cSC4CompressedRouteReader
	cS3DVector3 position;                         // +0x10, where the boat lies at the station
	cS3DVector3 direction;                        // +0x1c, and where it points then
	bool holdsDock;                               // +0x28, cSC4WatercraftManager::DoneDocking() is still to be called for the station, EndDocking()
	int32_t cellsRead;                            // +0x2c, cells of the route that are used up: those up to the one after the start cell of the boat (0 becomes 2), then those that became travel points
	bool routeStarted;                            // +0x30, the reader has skipped the first cellsRead cells already, Engine_AIPickLocation()
	bool active;                                  // +0x31, this information is filled in
};

// A cell that a boat goes to (16 bytes).
struct TravelPoint
{
	int32_t x;
	int32_t z;
	uint8_t triedDirections;                      // +0x08, one bit for each direction, Engine_AIPickLocation()
	int32_t direction;                            // +0x0c, 0 to 7 clockwise from north-west, -1 for a cell of a route
};

class cSC4Watercraft : public cSC4Automaton
{
public:
	// The states that only boats have. The numbers are those of DoStateTick() and HandleEnterState(), their names are ours.
	enum State
	{
		kStateRunAground = 0x46,
		kStateSinking,
		kStateRemove,                             // Remove(true)
		kStateFadeOut,                            // Remove(false)
		kStateDocking,
		kStateQueueing,                           // waits for a free dock
		kStateWaiting,                            // lies still, HandleEnterState()
		kStateFollowing,                          // is towed
		kStateUndocking
	};
	enum DriveDirection { kDriveNone, kDriveBackward, kDriveForward };   // TranslatePlayerDriveCommands(), names are ours

	cSC4Watercraft();   // 0x0056D9A0

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x00566F30

	// cSC4Automaton
	virtual bool Init();   // 0x0056DE40
	virtual bool Shutdown();   // 0x0056D0E0
	virtual void MoveTo(const cS3DVector3 *newPosition, const cS3DVector3 *newDirection);   // 0x00567D80
	virtual bool DoAnimationTick(uint32_t time, float elapsed);   // 0x00572CF0
	virtual cRZString &GetDebugExtraText() const;   // 0x00570AE0
	virtual bool DoStateTick(float elapsed);   // 0x00573340
	virtual bool HandleEnterState(tAutomataState *state);   // 0x0056E340
	virtual bool HandleExitState(const tAutomataState *state);   // 0x00570140
	virtual bool DoPlayerDriveTick(float elapsed);   // 0x0056D310
	virtual bool TranslatePlayerDriveCommands(tAutomataStatePlayerDrive *state, float elapsed);   // 0x0056E5C0

	// cSC4Occupant
	virtual bool Write(cIGZOStream &stream);   // 0x00566EE0
	virtual bool Read(cIGZIStream &stream);   // 0x00566F00
	virtual uint32_t GetGZCLSID();   // 0x0056DC60

	// cIGZMessageTarget2
	virtual bool DoMessage(cIGZMessage2 *message);   // 0x00569230

	virtual ~cSC4Watercraft();   // 0x0056DD20

	// Names marked with "ours" are not in the Mac builds. "Place is ours": the name is, but that it belongs to this function is our conclusion.
	int32_t BoatSize();   // 0x00566D60, 1 to 3
	bool IsNeighborTravelBoat();   // 0x00566DA0
	float Sign(float value);   // 0x00566E00, ours: -1 or 1
	void Assist_PickNewDir(int32_t attempt, int32_t current, int32_t &picked);   // 0x00566F60
	void Assist_DirIntoCell(int32_t cellDirection, int32_t &x, int32_t &z);   // 0x00567000
	float AccelerationFunction(const float &throttle);   // 0x00567080, the speed for a throttle
	float AccelerationFunctionInverse(const float &forSpeed);   // 0x005671D0, the throttle for a speed
	void LoadDriveParameters();   // 0x00567310
	cS3DVector3 GetSternPosition();   // 0x00567A50, ours: currentPosition - currentDirection * GetRadius()
	cS3DVector3 GetBowPosition();   // 0x00567AB0, ours: currentPosition + currentDirection * GetRadius()
	bool OnLand();   // 0x00567DF0
	void EndTowing();   // 0x00567E80
	bool Helper_OrientationCloseEnough(cS3DVector3 other);   // 0x00567ED0, less than two degrees from the direction
	int32_t Assist_PickInitialDir();   // 0x00567FD0
	bool OutOfBounds();   // 0x005681B0
	void Movement_PositionStraight(float elapsed, cS3DTransform &transform, cS3DVector3 &newPosition);   // 0x00568230
	void Movement_Pitch(cS3DTransform &transform);   // 0x005682F0, turns around the long axis of the boat in spite of its name
	int32_t Assist_DirLookup(int32_t index);   // 0x005684C0, direction from a travel point to the next one
	void Crash_DetermineCase();   // 0x00568570, place is ours
	bool Crash_InanimateCollisionDetection();   // 0x005687C0, place is ours
	bool DoFollowingTick(float elapsed);   // 0x005694B0
	bool Engine_MovementPossible();   // 0x005698E0
	void Movement_PositionTurning(float elapsed, cS3DTransform &transform, cS3DVector3 &newPosition, cS3DTransform &turn);   // 0x00569940
	void Movement_Rotation(cS3DTransform &transform);   // 0x00569E70
	void Crash_RegressToPreviousLocation();   // 0x0056A310
	bool Crash_SequenceSink();   // 0x0056A440
	bool Crash_SequenceRunAground(float elapsed);   // 0x0056AF90
	bool DoUndockingTick(float elapsed);   // 0x0056BD80
	bool Engine_DetectCollision();   // 0x0056C090
	void Movement_PositionNew(const float &elapsed);   // 0x0056C430
	void EndDocking();   // 0x0056D4D0
	void Ferry_ClearDockRequests();   // 0x0056D530
	bool InvalidateLookaheadCell(int32_t index);   // 0x0056D5F0
	void StopRegularEffects();   // 0x0056EFE0
	void StartRegularEffects();   // 0x0056F1E0, place is ours
	void Ferry_InitializeCurrentRoute(FerryStationInformation information);   // 0x0056F3F0
	FerryStationInformation Ferry_OtherStationInformation();   // 0x0056F480
	void SetNbrRouteData(std::vector<uint8_t> newRoute, cISC4Occupant *pier);   // 0x0056F510
	void Ferry_SetStationInformation(FerryStationInformation first, FerryStationInformation second, bool start);   // 0x0056F670
	void Ferry_SwitchActiveStation();   // 0x0056F700
	void DoCrashSequenceTick(float elapsed);   // 0x00570270
	void Ferry_DockRequests();   // 0x005704D0
	bool Engine_AIPickLocation();   // 0x00570620
	void Engine_AIBoatMotion(float elapsed);   // 0x00571880
	bool DoDockingTick(float elapsed);   // 0x00572770

	FerryStationInformation stations[2];          // +0x1e4, Ferry_SetStationInformation()
	FerryStationInformation currentRoute;         // +0x24c, a copy of one of the two, Ferry_InitializeCurrentRoute()
	cRZAutoRefCount<cSC4Watercraft> towedBoat;    // +0x280, DoMessage(), EndTowing()
	cRZAutoRefCount<cSC4Watercraft> towingBoat;   // +0x284, DoFollowingTick()
	bool isDocking;                               // +0x288, HandleEnterState() and HandleExitState()
	bool isQueueing;                              // +0x289
	cSC4CompressedRouteReader ferryRoute;         // +0x28c, reads currentRoute.route
	std::vector<TravelPoint> travelPoints;        // +0x2a4, up to ten cells ahead, Engine_AIPickLocation()
	bool isNearDock;                              // +0x2b0, water that is not navigable does not stop it, Crash_InanimateCollisionDetection()
	bool isTurningToNext;                         // +0x2b1, is halfway between its first two travel points and turns towards the point halfway to the third, Engine_AIBoatMotion()
	bool showsCloud;                              // +0x2b2, the boat of the player sinks after a collision with another boat: DoCrashSequenceTick() shows cloudEffect
	float maxAge;                                 // +0x2b4, 0: no limit. This one and the next ones in milliseconds: DoAnimationTick()
	float age;                                    // +0x2b8
	float adriftTime;                             // +0x2bc, adrift or idle, fades out after 60000
	float crashTime;                              // +0x2c0, runs twice as fast: DoStateTick() and DoCrashSequenceTick() both add the time
	float crashAngle;                             // +0x2c4, in radians, Crash_SequenceSink() and Crash_SequenceRunAground()
	bool sinksBowFirst;                           // +0x2c8, this one and the next: Crash_InanimateCollisionDetection(), Crash_SequenceSink()
	bool rollsToStarboard;                        // +0x2c9
	bool isSliding;                               // +0x2ca, still moves over the land, Crash_SequenceRunAground()
	bool wasTowed;                                // +0x2cb, set in the state kStateFollowing, only Init() clears it
	bool isAdrift;                                // +0x2cc, a boat that a tug can tow, cSC4WatercraftManager (0x005723D0) sets it
	float stillTime;                              // +0x2d0, without a movement
	float backwardTime;                           // +0x2d4, with a speed below 0
	bool isThrowingRope;                          // +0x2d8, until the effect reports its end to DoMessage()
	float speed;                                  // +0x2dc, below 0 backwards. It hides cSC4Automaton::speed
	float steering;                               // +0x2e0, positive to the left, Movement_PositionTurning()
	uint32_t field_0x2e4;                         // +0x2e4, Init() clears it, no other use was found
	cS3DVector3 previousPosition;                 // +0x2e8
	cS3DVector3 currentPosition;                  // +0x2f4
	cS3DVector3 previousDirection;                // +0x300
	cS3DVector3 currentDirection;                 // +0x30c
	cRZAutoRefCount<cISC4Occupant> nbrPier;       // +0x318, where a boat to a neighbor city starts, this one and the next three: SetNbrRouteData()
	std::vector<uint8_t> nbrRouteData;            // +0x31c
	cSC4CompressedRouteReader nbrRoute;           // +0x328
	bool usesNbrRoute;                            // +0x340

	// LoadDriveParameters() takes these from the automata group. Times are in milliseconds, angles in radians except for guidedTurnRate.
	float brakeFactor;                            // +0x344, times the acceleration, this one and the next two: TranslatePlayerDriveCommands()
	float playerTurnRate;                         // +0x348, steering for each millisecond that the key is held
	float playerTurnReturn;                       // +0x34c, steering that goes back each second without the key
	float drag;                                   // +0x350, speed that is lost each second, DoPlayerDriveTick()
	float distanceFactor;                         // +0x354, distance = this * speed * time
	float playerTurnBrake;                        // +0x358, times playerTurnReturn while the other key is held, TranslatePlayerDriveCommands()
	float minSpeed;                               // +0x35c
	float maxSpeed;                               // +0x360
	float minSteering;                            // +0x364
	float maxSteering;                            // +0x368
	float playerAcceleration;                     // +0x36c
	float forwardTurnRadius;                      // +0x370, Movement_PositionTurning()
	float backwardTurnRadius;                     // +0x374
	float acceleration;                           // +0x378, greatest change of the speed for each millisecond, Engine_AIBoatMotion()
	float steeringAcceleration;                   // +0x37c, the same for the steering
	float boatCrashRatio;                         // +0x380, the difference of the speeds of two boats, as a share of maxSpeed, from which a collision is a crash, Engine_DetectCollision()
	float obstacleCrashRatio;                     // +0x384, the same with the speed of the boat, for a collision with an obstacle
	float pitchPerSpeed;                          // +0x388, Movement_Rotation()
	float maxPitch;                               // +0x38c
	float rollPerSteering;                        // +0x390, Movement_Pitch()
	float maxRoll;                                // +0x394
	float crashDuration;                          // +0x398, how long kStateRunAground and kStateSinking last
	float maxSinkAngle;                           // +0x39c, crashAngle is maxSinkAngle * crashTime / crashDuration until it reaches this, Crash_SequenceSink()
	float slideFriction;                          // +0x3a0, this one and the next: Crash_SequenceRunAground()
	float maxRunAgroundAngle;                     // +0x3a4
	float runAgroundAngle;                        // +0x3a8, angle between the way back and the normal of the ground above which the boat slides onto the land, Crash_DetermineCase()
	float maxSlideStep;                           // +0x3ac, greatest change of the height
	float playerBoatCrashRatio;                   // +0x3b0, as boatCrashRatio, for the player
	float playerObstacleCrashRatio;               // +0x3b4
	float bumpSlowdown;                           // +0x3b8, times the speed after a collision with another boat that is no crash, Engine_DetectCollision()
	float minThrottle;                            // +0x3bc, AccelerationFunction()
	float maxThrottle;                            // +0x3c0
	float minBackwardTime;                        // +0x3c4, a key that is held for less time does nothing, TranslatePlayerDriveCommands()
	float minForwardTime;                         // +0x3c8
	float field_0x3cc;                            // +0x3cc, no use was found
	float maxTickTime;                            // +0x3d0
	float dockRequestDistance;                    // +0x3d4, Ferry_DockRequests() and Ferry_ClearDockRequests()
	float dockingDistance;                        // +0x3d8, closer than this the boat is guided to the dock, DoDockingTick()
	float guidedTurnRate;                         // +0x3dc, degrees for each millisecond, DoDockingTick() and DoFollowingTick()
	float guidedSpeed;                            // +0x3e0, DoDockingTick() and DoUndockingTick()

	cRZRandomSuper random;                        // +0x3e4, no use was found
	int32_t driveDirection;                       // +0xdac, one of DriveDirection
	cRZAutoRefCount<cISC4VisualEffect> cloudEffect;   // +0xdb0, SMLmushroomcloud, the names are from Init()
	cRZAutoRefCount<cISC4VisualEffect> groundingEffect;   // +0xdb4, boat_grounding
	cRZAutoRefCount<cISC4VisualEffect> splashEffect;   // +0xdb8, boat_splash
	cRZAutoRefCount<cISC4VisualEffect> ropeThrowEffect;   // +0xdbc, tugropethrow
	cRZAutoRefCount<cISC4VisualEffect> ropeEffect;   // +0xdc0, tugropeconnection
	cRZAutoRefCount<cISC4VisualEffect> waterskiEffect;   // +0xdc4, waterski

private:
	struct CheckLayout;
};

struct cSC4Watercraft::CheckLayout
{
	typedef char Station[sizeof(FerryStationInformation) == 0x34 && offsetof(FerryStationInformation, active) == 0x31 ? 1 : -1];
	typedef char Point[sizeof(TravelPoint) == 0x10 ? 1 : -1];
	typedef char AtStations[offsetof(cSC4Watercraft, stations) == 0x1e4 ? 1 : -1];
	typedef char AtTowed[offsetof(cSC4Watercraft, towedBoat) == 0x280 ? 1 : -1];
	typedef char AtPoints[offsetof(cSC4Watercraft, travelPoints) == 0x2a4 ? 1 : -1];
	typedef char AtStillTime[offsetof(cSC4Watercraft, stillTime) == 0x2d0 ? 1 : -1];
	typedef char AtPier[offsetof(cSC4Watercraft, nbrPier) == 0x318 ? 1 : -1];
	typedef char AtBrake[offsetof(cSC4Watercraft, brakeFactor) == 0x344 ? 1 : -1];
	typedef char AtCrash[offsetof(cSC4Watercraft, crashDuration) == 0x398 ? 1 : -1];
	typedef char AtRandom[offsetof(cSC4Watercraft, random) == 0x3e4 ? 1 : -1];
	typedef char AtEffects[offsetof(cSC4Watercraft, cloudEffect) == 0xdb0 ? 1 : -1];
	typedef char Size[sizeof(cSC4Watercraft) == 0xdc8 ? 1 : -1];
};

#endif
