#ifndef SC4_CSC4HELICOPTER_H
#define SC4_CSC4HELICOPTER_H
// cSC4Helicopter (0x278 bytes): helicopters, those that the city sends and those that the player flies.
// SC4000/SC4Automata/source/SC4Helicopter.cpp in the Mac builds, which give the names of the functions and of HELI_DATA, HELI_TYPE_DATA and mv.
// Order of the virtual functions: class tables 0x00A991E0 (132 slots), 0x00A99158, 0x00A9913C, 0x00A990D8, 0x00A990C0 and 0x00A990B0.
// Names of the fields are ours. They are shown by the constructor (0x0053C6E0), Init() (0x0053A410) and the functions named beside them.
// The flight model works in units of 0.3 city units, in seconds and in tenths of a degree.
#include <stddef.h>
#include "cISC4VisualEffect.h"
#include "cRZAutoRefCount.h"
#include "cS3DTransform.h"
#include "cS3DVector3.h"
#include "cSC4Aircraft.h"

// What one kind of helicopter can do (0x7c bytes). The table at 0x00B09B70 has one entry for each kind. 0x005385C0 gives each
// helicopter its own copy (0x005345A0, all but the first field, which becomes 0); LoadDriveParameters() and LoadPlayerDriveParameters() change that copy.
struct HELI_TYPE_DATA
{
	int32_t field_0x00;
	int32_t field_0x04;
	int32_t field_0x08;
	float maxRoll;                                // +0x0c
	float field_0x10;
	float maxPitch;                               // +0x14
	float field_0x18;
	float maxPitchRate;                           // +0x1c
	float maxHeadingRate;                         // +0x20
	float maxRollRate;                            // +0x24
	char pad_0x28[0x18];
	float field_0x40;
	char pad_0x44[8];
	int32_t field_0x4c;
	char pad_0x50[0xc];
	float mass;                                   // +0x5c
	float power;                                  // +0x60, CalculateEnginePower()
	float sideDamping;                            // +0x64, MoveXZReal()
	float maxSpeed;                               // +0x68
	float dragFactor;                             // +0x6c, MoveXZReal()
	float turnDrag;                               // +0x70, YawPitchRollSlideReal()
	float shownRoll;                              // +0x74, how much of the roll the model shows
	float shownPitch;                             // +0x78
};

// A part of the flight model that moves (0x94 bytes, constructor 0x00535BF0). Our name.
struct HELI_NODE
{
	HELI_NODE *next;                              // +0x00
	HELI_NODE *field_0x04;
	char pad_0x08[0x10];
	cS3DVector3 position;                         // +0x18, in nodes[1] in units of the flight model
	cS3DTransform transform;                      // +0x24
	cS3DTransform shownTransform;                 // +0x5c, goes to SetTransform()
};

// A mass that moves, Apply_Force().
struct mv
{
	float mass;
	float speed;
	cS3DVector3 velocity;
};

// State of the flight model (0x1d0 bytes, constructor 0x00535970). PhysicsInit() sets the fields.
struct HELI_DATA
{
	HELI_TYPE_DATA *type;                         // +0x00
	int32_t state;                                // +0x04: 0 stands, 1 flies, 4 starts, 5 falls, 6 has crashed. SetHelicopterState() and NextFrame()
	uint32_t flags;                               // +0x08
	int32_t verticalDirection;                    // +0x0c, 1 or -1, MoveYReal()
	float lastX;                                  // +0x10, NextFrame()
	float lastZ;
	float currentX;                               // +0x18
	float currentZ;
	cS3DTransform bodyTransform;                  // +0x20
	cS3DTransform rotorTransform;                 // +0x58
	HELI_NODE *nodes[10];                         // +0x90, the second one is the helicopter itself
	char pad_0xb8[8];
	int32_t field_0xc0;
	float field_0xc4;
	mv movement;                                  // +0xc8, speed is the speed forward
	float turnMass;                               // +0xdc
	float airSpeed;                               // +0xe0, Apply_Force()
	cS3DVector3 turnRates;                        // +0xe4, of pitch, heading and roll
	cS3DVector3 direction;                        // +0xf0
	float heading;                                // +0xfc, SetOrientation()
	int32_t slowTime;                             // +0x100, MoveXZReal()
	float roll;                                   // +0x104
	float field_0x108;
	float pitch;                                  // +0x10c, more than 0 is nose down
	float field_0x110;
	float field_0x114;
	float field_0x118;
	float field_0x11c;
	float field_0x120;
	float climbSpeed;                             // +0x124, MoveYReal()
	float groundSpeed;                            // +0x128, MoveXZReal()
	float groundAcceleration;                     // +0x12c, change of the ground speed in a step
	float stepX;                                  // +0x130
	float stepZ;
	float height;                                 // +0x138, above the ground, MoveYReal()
	int32_t field_0x13c;
	int32_t field_0x140;
	int32_t field_0x144;
	float rotorSpeed;                             // +0x148, from 0 to 400, CalculateEnginePower()
	int32_t field_0x14c;
	float groundHeight;                           // +0x150
	float roofHeight;                             // +0x154, of the building below, or groundHeight
	char pad_0x158[0x10];
	float field_0x168;
	int32_t field_0x16c;
	int32_t isBelowWater;                         // +0x170, MoveYReal()
	char pad_0x174[0x34];
	int32_t field_0x1a8;
	int32_t field_0x1ac;
	int32_t field_0x1b0;
	int32_t field_0x1b4;
	int32_t field_0x1b8;
	int32_t field_0x1bc;
	float field_0x1c0;
	float flightTime;                             // +0x1c4, NextFrame()
	float field_0x1c8;                            // part of a starting time that is left, NextFrame(); the pitch is multiplied by it
	int32_t engineRuns;                           // +0x1cc, SetHelicopterState()
};

// What the pilot does and the forces that come from it (constructor 0x00534670). Our name.
struct HELI_CONTROL
{
	HELI_CONTROL();   // 0x00534670

	float roll;                                   // +0x00, this one and the next three from -100 to 100, lift from -150
	float pitch;                                  // +0x04, less than 0 is forward
	float lift;                                   // +0x08
	float yaw;                                    // +0x0c
	cS3DVector3 rotorTilt;                        // +0x10, YawPitchRollSlideReal()
	cS3DVector3 up;                               // +0x1c, of the helicopter, MoveXZReal()
	float enginePower;                            // +0x28, CalculateEnginePower()
	float throttle;                               // +0x2c
	float field_0x30;
	cS3DVector3 force;                            // +0x34
};

class cSC4Helicopter : public cSC4Aircraft
{
public:
	cSC4Helicopter();   // 0x0053C6E0

	// cSC4Automaton
	virtual bool Init();   // 0x0053A410
	virtual bool Shutdown();   // 0x00539660
	virtual void SetOrientation(const cS3DVector3 &orientation);   // 0x00535560
	virtual uint16_t GetCallNumber() const;   // 0x0053C840
	virtual void SetCallNumber(uint16_t value);   // 0x0053C850
	virtual void SetDispatchState(uint32_t value);   // 0x0053A360
	virtual uint32_t GetDispatchState() const;   // 0x0053C860
	virtual bool DoAnimationTick(uint32_t time, float elapsed);   // 0x0053C5E0
	virtual bool LoadModels();   // 0x00533C20
	virtual void UpdateEffects();   // 0x00538330
	virtual bool HandleEnterState(tAutomataState *state);   // 0x00535480
	virtual bool HandleExitState(const tAutomataState *state);   // 0x005354F0
	virtual bool DoPlayerDriveTick(float elapsed);   // 0x0053BAA0
	virtual bool TranslatePlayerDriveCommands(tAutomataStatePlayerDrive *state, float elapsed);   // 0x005399D0

	virtual bool PlaceSelf();   // 0x00534460
	virtual uint32_t GetModelResourceInstance();   // 0x00533C30   slot 130
	virtual void GetNewDirection(const cS3DVector3 &from, cS3DVector3 &newDirection);   // 0x00535820   slot 131

	// cSC4Occupant
	virtual bool Write(cIGZOStream &stream);   // 0x005343C0
	virtual bool Read(cIGZIStream &stream);   // 0x00534400
	virtual uint32_t GetGZCLSID();   // 0x0053C830

	virtual ~cSC4Helicopter();   // 0x0053C8C0

	void PhysicsShutdown();   // 0x00533C40
	float IntegrateRate(float force, float mass, float rate, float elapsed, float drag);   // 0x00533D50, name is ours
	void SetHelicopterState(uint32_t newState);   // 0x00533DC0
	void OnPlayerTakeOver();   // 0x00533FA0
	void LoadDriveParameters(HELI_TYPE_DATA *type);   // 0x005340A0
	void LoadPlayerDriveParameters(HELI_TYPE_DATA *type);   // 0x00534270
	void CalculateEnginePower(HELI_DATA *data, float elapsed);   // 0x005346D0
	void MoveYReal(HELI_DATA *data, float elapsed);   // 0x005348C0
	void Get3dDrag(float throttle, HELI_DATA *data, cS3DVector3 *drag, float groundSpeed);   // 0x00534AB0
	void Apply_Force(const cS3DVector3 &force, mv &movement, float elapsed, const cS3DVector3 &drag, float *speed);   // 0x00534C90
	void BuildRotation(cS3DMatrix3 &rotation, float heading, float pitch, float roll);   // 0x00534D80, name is ours
	void AI_StartEngine();   // 0x00534E20
	void AI_ControlReset(float elapsed);   // 0x00534F70
	void AI_ControlMaintainPositionXZ(float elapsed);   // 0x00535180
	void AI_ControlHover(float altitude, float elapsed);   // 0x005353C0
	void RespondToCrimeScene();   // 0x00535760
	void PhysicsInit(HELI_DATA *data, const cS3DVector3 &start);   // 0x00535D80
	void WeathervaneTransverseForce(HELI_DATA *data, cS3DVector3 *force);   // 0x00536650
	float LiftCoeff(HELI_DATA *data);   // 0x005367C0
	void AI_ControlMoveXZ(const cS3DVector3 &way, float time, float elapsed);   // 0x005368B0
	void AI_ControlLiftOverBuildings(float elapsed);   // 0x00537130
	void AI_AimSpotlight(const cS3DVector3 &target, float elapsed);   // 0x005372F0
	void UpdateSpotlight();   // 0x00537B80
	void InitHeliData(int32_t type);   // 0x005385C0, name is ours
	void YawPitchRollSlideReal(HELI_DATA *data, float elapsed);   // 0x00538860
	void MoveXZReal(HELI_DATA *data, float elapsed);   // 0x00539000
	void NextFrame(HELI_DATA *data, float elapsed);   // 0x005397C0
	void DetectCollisions();   // 0x0053AC50
	void UpdatePhysics(float elapsed);   // 0x0053B4E0, in seconds
	void AI_PursueGoal(float elapsed);   // 0x0053BBA0, in seconds

	bool hasTakeOffPosition;                      // +0x1ec, Init()
	cS3DVector3 takeOffPosition;                  // +0x1f0, it also lands there
	float hoverHeight;                            // +0x1fc, TranslatePlayerDriveCommands()
	cRZAutoRefCount<cISC4VisualEffect> searchlightEffect;   // +0x200, fx_00_searchlight, the beam, Init() and UpdateSpotlight()
	cRZAutoRefCount<cISC4VisualEffect> spotlightEffect;   // +0x204, copter_spotlight, where the beam meets the ground
	cS3DVector3 searchPosition;                   // +0x208, where the searchlight points
	cS3DVector3 searchlightDirection;             // +0x214, as seen from the helicopter
	bool searchlightOn;                           // +0x220, UpdateSpotlight()
	cRZAutoRefCount<cISC4VisualEffect> groundEffect;   // +0x224, heli_closetoground, UpdateEffects()
	cRZAutoRefCount<cISC4VisualEffect> indicatorEffect;   // +0x228, aircraftindicate, on the ground below the helicopter
	cSC4ModelRegEffects stillBladeEffects;        // +0x22c, the rotor while the engine stands
	cSC4ModelRegEffects bladeEffects;             // +0x240, the rotor while the engine runs
	HELI_DATA *heliData;                          // +0x254
	HELI_CONTROL *control;                        // +0x258
	bool isLanding;                               // +0x25c, AI_PursueGoal() sets it; UpdatePhysics() then moves it to takeOffPosition until it stands
	float pitchRate;                              // +0x260, this one and the next three: LoadPlayerDriveParameters(), TranslatePlayerDriveCommands()
	float rollRate;                               // +0x264
	float liftRate;                               // +0x268
	float reverseFactor;                          // +0x26c, for a control that goes back to the middle
	uint16_t callNumber;                          // +0x270, GetCallNumber()
	uint32_t dispatchState;                       // +0x274, GetDispatchState()

private:
	struct CheckLayout;
};

struct cSC4Helicopter::CheckLayout
{
	typedef char AtNodePosition[offsetof(HELI_NODE, position) == 0x18 ? 1 : -1];
	typedef char NodeSize[sizeof(HELI_NODE) == 0x94 ? 1 : -1];
	typedef char TypeSize[sizeof(HELI_TYPE_DATA) == 0x7c ? 1 : -1];
	typedef char AtNodes[offsetof(HELI_DATA, nodes) == 0x90 ? 1 : -1];
	typedef char AtMovement[offsetof(HELI_DATA, movement) == 0xc8 ? 1 : -1];
	typedef char AtHeading[offsetof(HELI_DATA, heading) == 0xfc ? 1 : -1];
	typedef char AtRotorSpeed[offsetof(HELI_DATA, rotorSpeed) == 0x148 ? 1 : -1];
	typedef char DataSize[sizeof(HELI_DATA) == 0x1d0 ? 1 : -1];
	typedef char AtForce[offsetof(HELI_CONTROL, force) == 0x34 ? 1 : -1];
	typedef char AtTakeOffPosition[offsetof(cSC4Helicopter, takeOffPosition) == 0x1f0 ? 1 : -1];
	typedef char AtStillBlade[offsetof(cSC4Helicopter, stillBladeEffects) == 0x22c ? 1 : -1];
	typedef char AtHeliData[offsetof(cSC4Helicopter, heliData) == 0x254 ? 1 : -1];
	typedef char Size[sizeof(cSC4Helicopter) == 0x278 ? 1 : -1];
};

#endif
