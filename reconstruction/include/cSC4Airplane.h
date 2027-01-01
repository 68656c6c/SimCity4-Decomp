#ifndef SC4_CSC4AIRPLANE_H
#define SC4_CSC4AIRPLANE_H
// cSC4Airplane (0x358 bytes): airplanes, those that the city sends and those that the player flies. Some drop water or write in the sky.
// SC4000/SC4Automata/source/SC4Airplane.cpp in the Mac builds, which give the names of the functions, of State and of Controls.
// Order of the virtual functions: class tables 0x00A94B38 (130 slots), 0x00A94AB0, 0x00A94A94, 0x00A94A30, 0x00A94A1C and 0x00A94A0C.
// Names of the fields are ours. They are shown by the constructor (0x004FCFE0), Init() (0x005017C0) and the functions named beside them.
#include <stddef.h>
#include "cISC4OccupantFilter.h"
#include "cISC4VisualEffect.h"
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cSC4Aircraft.h"

struct cS3DTransform;

class cSC4Airplane : public cSC4Aircraft
{
public:
	// The numbers are those of SetAirplaneState() and UpdatePhysics(), their names are ours.
	enum State { kStateStopped, kStateOnGround, kStateTakingOff, kStateFlying };

	// What the pilot does, each from -1 to 1. Meaning of each field: UpdateOrientation(), CalculateForces() and TranslatePlayerDriveCommands().
	struct Controls
	{
		float pitch;
		float roll;
		float yaw;
		float throttle;                           // in the air not below minFlightThrottle
		float flaps;                              // from 0 to 1
		float trim;                               // added to the pitch, within maxTrim
	};

	cSC4Airplane();   // 0x004FCFE0

	// cSC4Automaton
	virtual bool Init();   // 0x005017C0
	virtual bool Shutdown();   // 0x004FD2C0
	virtual void SetOrientation(const cS3DVector3 &orientation);   // 0x004FD420
	virtual uint16_t GetCallNumber() const;   // 0x004FD290
	virtual void SetCallNumber(uint16_t value);   // 0x004FD2A0
	virtual void SetDispatchState(uint32_t value);   // 0x004FCFC0
	virtual uint32_t GetDispatchState() const;   // 0x006EB140
	virtual bool HandlePlayerDriveCommand(int32_t command, bool pressed);   // 0x004FF6E0
	virtual bool DoAnimationTick(uint32_t time, float elapsed);   // 0x00504980
	virtual void UpdateEffects();   // 0x004FF3F0
	virtual bool HandleEnterState(tAutomataState *state);   // 0x004FD640
	virtual bool HandleExitState(const tAutomataState *state);   // 0x004FD700
	virtual bool DoPlayerDriveTick(float elapsed);   // 0x00504AF0
	virtual bool TranslatePlayerDriveCommands(tAutomataStatePlayerDrive *state, float elapsed);   // 0x00501080

	// cSC4Occupant
	virtual bool Write(cIGZOStream &stream);   // 0x004FD380
	virtual bool Read(cIGZIStream &stream);   // 0x004FD3C0
	virtual uint32_t GetGZCLSID();   // 0x004FD280

	virtual ~cSC4Airplane();   // 0x004FDFD0

	void LoadDriveParameters();   // 0x004FC910
	void LoadPlayerDriveParameters();   // 0x004FCCA0
	void SetAirplaneState(State newState);   // 0x004FCEF0
	float GetBaseAltitude() const;   // 0x004FD750, the name is estimated: height of the highest building or of the highest ground
	float EvaluateClearance(const cS3DVector3 &start, const cS3DVector3 &heading) const;   // 0x004FD790, the steepest slope in the way
	int32_t AI_ApproachAltitude(float altitude, bool flapsDown, float elapsed);   // 0x004FD8A0, 1 climbs, -1 descends, 0 is there
	bool AI_Stop(float elapsed);   // 0x004FDCF0
	void UpdateOrientation(const cS3DVector3 &newVelocity, cS3DVector3 &heading, const Controls &input, cS3DTransform &transform, float elapsed);   // 0x004FE050
	cS3DVector3 CalculateForces(const cS3DVector3 &newVelocity, const cS3DVector3 &heading, const Controls &input) const;   // 0x004FE850
	float CalculateClimbSlope();   // 0x004FF840
	float CalculateDescentSlope();   // 0x004FFAE0
	float CalculateTurnRate();   // 0x004FFD80
	void PickApproachBox(const cS3DVector3 &runwayStart, const cS3DVector3 &runwayDirection);   // 0x005000B0
	bool AI_TurnToVector(const cS3DVector3 &heading, float elapsed);   // 0x005004A0
	bool AI_FollowRay(const cS3DVector3 &origin, const cS3DVector3 &heading, float elapsed);   // 0x00500680
	void AI_Taxi(const cS3DVector3 &goal, float elapsed);   // 0x00500980
	bool AI_FollowVectorAndTurn(const cS3DVector3 &entry, const cS3DVector3 &corner, const cS3DVector3 &exit, float elapsed);   // 0x00500D50
	void DetectCollisions();   // 0x00501C30
	void PickRunwayDirection(const cS3DVector3 &airport, cS3DVector3 &runwayStart, cS3DVector3 &runwayDirection, bool landing);   // 0x00502520
	bool AI_TakeOff(float elapsed);   // 0x00502850
	bool AI_GotoDestination(const cS3DVector3 &goal, float elapsed);   // 0x00502BC0
	bool AI_Land(float elapsed);   // 0x00503030
	bool FindFireNearLocation(const cS3DVector3 &location, cS3DVector3 &fire) const;   // 0x00503B50
	void UpdatePhysics(float elapsed);   // 0x00503CB0, in seconds
	void AI_PursueGoal(float elapsed);   // 0x00504590, in seconds

	State airplaneState;                          // +0x1ec, SetAirplaneState()
	Controls controls;                            // +0x1f0
	cRZAutoRefCount<cISC4VisualEffect> propStillEffect;   // +0x208, fx_00_planepropstill, Init() and UpdateEffects()
	cRZAutoRefCount<cISC4VisualEffect> propEffect;   // +0x20c, fx_00_planeprop
	cRZAutoRefCount<cISC4VisualEffect> indicatorEffect;   // +0x210, aircraftindicate, on the ground below the airplane
	cRZAutoRefCount<cISC4VisualEffect> dropEffect;   // +0x214, fx_00_waterdrop or the sky writing
	cS3DVector3 skyWritingPosition;               // +0x218, registration point fx_00_skywriting of the model, Init()
	int32_t skyWritingEffect;                     // +0x224, which of the six names in the table 0x00B21B08, HandlePlayerDriveCommand()
	bool isDropping;                              // +0x228, dropEffect runs
	float dropTime;                               // +0x22c, seconds left
	int32_t dropsLeft;                            // +0x230, three again on the ground, SetAirplaneState()
	cS3DVector3 velocity;                         // +0x234
	float pitch;                                  // +0x240, this one and the next two in radians: UpdateOrientation()
	float roll;                                   // +0x244
	float heading;                                // +0x248
	float mass;                                   // +0x24c, this one and the next ones: LoadDriveParameters(), CalculateForces()
	float wingArea;                               // +0x250
	float takeoffSpeed;                           // +0x254
	float maxSpeed;                               // +0x258
	float maxPitchRate;                           // +0x25c
	float maxRollRate;                            // +0x260
	float field_0x264;
	float field_0x268;
	float field_0x26c;
	char pad_0x270[4];
	float maxPitch;                               // +0x274
	float maxRoll;                                // +0x278
	float maxYawRate;                             // +0x27c
	float maxThrust;                              // +0x280
	float flapFactor;                             // +0x284
	char pad_0x288[4];
	float climbSlope;                             // +0x28c, CalculateClimbSlope()
	float descentSlope;                           // +0x290, CalculateDescentSlope()
	float turnRate;                               // +0x294, radians per second, CalculateTurnRate()
	float stallAngle;                             // +0x298
	float liftAtZero;                             // +0x29c
	float liftAtStall;                            // +0x2a0
	float liftAtRightAngle;                       // +0x2a4
	int32_t takeOffPhase;                         // +0x2a8, AI_TakeOff()
	int32_t landingPhase;                         // +0x2ac, AI_Land()
	cS3DVector3 startPoint;                       // +0x2b0, where the way began, AI_GotoDestination()
	cS3DVector3 approach[4];                      // +0x2bc, PickApproachBox(); AI_TakeOff() keeps the two ends of the runway in the first two
	int32_t approachCorner;                       // +0x2ec, AI_Land(); AI_GotoDestination() counts the parts of its way here
	cS3DVector3 runwayEnd;                        // +0x2f0, PickRunwayDirection()
	int32_t turnPhase;                            // +0x2fc, AI_FollowVectorAndTurn()
	float throttleRate;                           // +0x300, this one and the next ones: LoadPlayerDriveParameters(), TranslatePlayerDriveCommands()
	float minFlightThrottle;                      // +0x304
	float rollRate;                               // +0x308
	float pitchUpRate;                            // +0x30c
	float pitchDownRate;                          // +0x310
	float flapRate;                               // +0x314
	float approachFlapRate;                       // +0x318
	float approachThrottle;                       // +0x31c
	float approachPitch;                          // +0x320
	float maxTrim;                                // +0x324
	float yawRate;                                // +0x328
	float trimRate;                               // +0x32c
	uint16_t callNumber;                          // +0x330, GetCallNumber()
	uint32_t dispatchState;                       // +0x334, GetDispatchState()
	cS3DVector3 fireLocation;                     // +0x338, where it looks for a fire, AI_PursueGoal()
	cRZAutoRefCount<cISC4OccupantFilter> fireFilter;   // +0x344, FindFireNearLocation()
	bool hasParkingPosition;                      // +0x348, Read()
	cS3DVector3 parkingPosition;                  // +0x34c

private:
	struct CheckLayout;
};

struct cSC4Airplane::CheckLayout
{
	typedef char AtState[offsetof(cSC4Airplane, airplaneState) == 0x1ec ? 1 : -1];
	typedef char AtEffect[offsetof(cSC4Airplane, propStillEffect) == 0x208 ? 1 : -1];
	typedef char AtVelocity[offsetof(cSC4Airplane, velocity) == 0x234 ? 1 : -1];
	typedef char AtMaxPitch[offsetof(cSC4Airplane, maxPitch) == 0x274 ? 1 : -1];
	typedef char AtStall[offsetof(cSC4Airplane, stallAngle) == 0x298 ? 1 : -1];
	typedef char AtThrottleRate[offsetof(cSC4Airplane, throttleRate) == 0x300 ? 1 : -1];
	typedef char AtFilter[offsetof(cSC4Airplane, fireFilter) == 0x344 ? 1 : -1];
	typedef char Size[sizeof(cSC4Airplane) == 0x358 ? 1 : -1];
};

#endif
